#include "svc_mq.h"

namespace svc_file
{

    FileRemoveMQ::FileRemoveMQ(SVCData::ptr svc_data,
                               const std::shared_ptr<bitefdfs::FDFSClient> &fdfs_client,
                               const bitemq::MQClient::ptr &mq_client,
                               const bitemq::declare_settings &settings):
                                _svc_data(svc_data),
                                _fdfs_client(fdfs_client),
                                _subscriber(bitemq::MQFactory::create<bitemq::Subscriber>(mq_client, settings))
                               {


            _subscriber->consume(std::bind(&FileRemoveMQ::callback, this, std::placeholders::_1, std::placeholders::_2));
        
     }

    void FileRemoveMQ::callback(const char *body, size_t len){
        
        api_message::DeleteFileMsg msg;
        auto ret = msg.ParseFromArray(body, len);
        if (ret == false){
            ERR("文件删除消息反序列化失败");
            return;
        }

        // 反序列化成功
        // 1. 获取文件源信息
        // 2.根据原信息中的文件路径,在fastdfs中删除数据
        // 3. 删除文件元信息
        int sz = msg.file_id_size();
        for (int i = 0; i < sz; i++){
            auto file = _svc_data->getFileMeta(msg.file_id(i));
            if (file.get() == nullptr){
                ERR("文件元信息不存在");
                continue;
            }
           std::string fid = file->file_id();
           bitefdfs::FDFSClient::remove(fid);
           _svc_data->removeFileMeta(fid);
           DBG("文件删除成功, {} - {}" ,  msg.file_id(i), fid);
        }

    }
}