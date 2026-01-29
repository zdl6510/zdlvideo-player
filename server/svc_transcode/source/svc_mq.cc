#include "svc_data.h"
#include <message.pb.h>
#include "svc_mq.h"
#include <filesystem>

namespace svc_transcode
{

    TranscodeMQ::TranscodeMQ(const SvcData::ptr &svc_data,
                             const bitehls::HLSTranscoder::ptr &transcoder,
                             const bitemq::MQClient::ptr &mq_client,
                             const std::string &temp_path,
                             const bitemq::declare_settings &transcode_settings,
                             const std::string &access_url) : _svc_data(svc_data),
                                                            _svc_worker(std::make_shared<SvcWorker>()),
                                                            _transcoder(transcoder),
                                                            _temp_path(temp_path),
                                                            _access_url(access_url)
    {

        std::filesystem::create_directories(_temp_path);
        _subscriber = bitemq::MQFactory::create<bitemq::Subscriber>(mq_client, transcode_settings);
        _subscriber->consume([this](const char *body, size_t len){
            this->callback(body, len);
        });
    }

    // 回调函数
    void TranscodeMQ::callback(const char *body, size_t len)
    {

        // 1. 对信息进行反序列化 提取信息中的视频Id
        api_message::HLSTranscodeMsg msg;
        if (!msg.ParseFromArray(body, len))
        {
            ERR("file deserialization failed!");
            return;
        }

        for (int i = 0; i < msg.video_id_size(); i++)
        {
            // 若遇到较大的视频，处理时间过长，会导致转码服务器中断

            // transcode(msg.video_id(i));
            auto task = [this, vid = msg.video_id(i)]()
            {
                this->transcode(vid);
            };
            _svc_worker->addTask(std::move(task));
            DBG("视频转码任务任务添加成功{}", msg.video_id(i));
        }
    }
    bool TranscodeMQ::transcode(const std::string &vid)
    {
        std::string local_path, m3u8_path;
        std::vector<std::string> old_pieces;
        try
        {
            // 2. 通过视频Id获取视频源信息，提取视频的存储路径
            auto video_info = _svc_data->getVideo(vid);
            // 3. 提取文件Id 获取源信息 同时获取文件存储路径
            auto fid = video_info->video_fid();
            auto file = _svc_data->getFile(fid);
            auto file_path = file->path();
            // 4. 从fdfs通过文件存储路径下载文件到本地
            local_path = _temp_path + "/" + vid;
            bool ret = bitefdfs::FDFSClient::download_to_file(file_path, local_path);
            if (!ret)
            {
                ERR("download file from fdfs failed! {}-{}-{}-{}", vid, fid, file_path, local_path);
                throw vp_error::VPException(vp_error::VpError::TRANSCODE_FAILED);
            }
            // 5. 调用hls解码器 对视频进行解码 会生成一堆解码后的文件
            m3u8_path = _temp_path + "/" + vid + ".m3u8";
            ret = _transcoder->transcode(local_path, m3u8_path);
            if (!ret)
            {
                ERR("transcode failed! {}-{}", local_path, m3u8_path);
                throw vp_error::VPException(vp_error::VpError::TRANSCODE_FAILED);
            }
            // 1. m3u8文件 内部记录所有的视频分片信息 以及获取的方式
            // 2. ts文件 视频分片数据
            // 6. 解析m3u8文件上的所有的分片信息 改动他们的文件信息
            bitehls::M3U8Info m3u8_info(m3u8_path);
            ret = m3u8_info.parse();
            if (!ret)
            {
                ERR("parse m3u8 file failed! {}", m3u8_path);
                throw vp_error::VPException(vp_error::VpError::TRANSCODE_FAILED);
            }
            auto &ts_pieces = m3u8_info.pieces();

            for (auto &piece : ts_pieces){
                auto ts_local_path = _temp_path + "/" + piece.second;
                old_pieces.emplace_back(ts_local_path);
            }
            for (auto &piece : ts_pieces)
            {
                // 7. 将生成的ts文件，上传到fdfs，并获取到他们的存储路径，同时修改m3u8文件上的信息
                auto &[_, s] = piece;
                auto ts_local_path = _temp_path + "/" + s;
                auto ts_remote_path = bitefdfs::FDFSClient::upload_from_file(ts_local_path);
                if (!ts_remote_path)
                {
                    ERR("upload file to fdfs failed! {}", ts_local_path);
                    break;
                }
                auto file_id = biteutil::Random::code();
                s = _access_url + file_id;
                // 现在将生成的 ts文件信息添加到数据库
                vp_data::File ts_file;
                ts_file.set_file_id(file_id);
                ts_file.set_path(*ts_remote_path);
                ts_file.set_mime("video/MP2T");
                ts_file.set_size(std::filesystem::file_size(ts_local_path));
                ts_file.set_uploader_uid(file->uploader_uid());
                _svc_data->newFile(ts_file);
            }
            m3u8_info.write();
            auto m3u8_remote_path = bitefdfs::FDFSClient::upload_from_file(m3u8_path);
            if (!m3u8_remote_path)
            {
                ERR("upload file to fdfs failed! {}-{}", m3u8_path, *m3u8_remote_path);
                throw vp_error::VPException(vp_error::VpError::TRANSCODE_FAILED);
            }
            // 8. 将 m3u8文件的存储路径 更新到文件源信息中 （并修改文件 mime）
            file->set_path(*m3u8_remote_path);
            file->set_mime("application/x-mpegURL");
            file->set_size(std::filesystem::file_size(m3u8_path));
            _svc_data->setFile(file);
            // 9. 修改视频源信息 转码中-》审核中
            video_info->set_status(vp_data::VideoStatus::AUDITING);
            _svc_data->setVideo(video_info);
            // 11. 删除FDFS中转码前的临时文件
            bitefdfs::FDFSClient::remove(file_path);
        }
        catch (const std::exception &e)
        {
            ERR("transcoding ecxeption: {}", e.what());
        }
        // 10. 删除所有临时文件
        std::filesystem::remove(local_path);
        std::filesystem::remove(m3u8_path);
        for (auto &s : old_pieces)
            std::filesystem::remove(s);

        return true;
    }
}