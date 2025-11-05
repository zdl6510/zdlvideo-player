#include "svc_rpc.h"
#include <bite_scaffold/util.h>
#include <bite_scaffold/fdfs.h>
#include <bite_scaffold/rpc.h>
#include "../../common/error.h"

namespace svc_file
{
    const size_t FileServiceImpl::uuid_length = 16;
    FileServiceImpl::FileServiceImpl(const svc_file::SVCData::ptr &svc_data) : _svc_data(svc_data)
    {
    }
    void FileServiceImpl::uploadPhoto(::google::protobuf::RpcController *controller,
                                      const ::api_message::UploadImageReq *request,
                                      ::api_message::UploadImageRsp *response,
                                      ::google::protobuf::Closure *done)
    {
        brpc::ClosureGuard done_guard(done);

        // 1. 获取请求元素：请求id，会话id，（用于获取用户id） 文件数据 文件mime
        const std::string &rid = request->requestid();
        const std::string &sid = request->sessionid();
        auto &file_info = request->fileinfo();
        const std::string &file_data = file_info.filedata();
        const std::string &file_mime = file_info.filemime();
        try
        {
            // 2. 从缓存中它通过会话id查询会话信息们获取用户id（缓存没有命中就从数据库查询）
            auto p_uploader = _svc_data->getSessionUser(sid);
            if (!p_uploader)
            {
                // response->set_errorcode(-1);
                // response->set_errormsg("session not found： " + sid);
                // response->set_requestid(rid);
                // return;

                throw vp_error::VpException(vp_error::VpError::INVAILD_SESSION);
            }
            // 3. 将文件数据上传到fastdfs进行储存，并获取fdfs文件的id--作为储存path

            size_t file_size = file_data.size();
            auto file_path = bitefdfs::FDFSClient::upload_from_buff(file_data);
            if (!file_path)
            {
                // response->set_requestid(rid);
                // response->set_errorcode(-2);
                // response->set_errormsg("文件上传失败");
                // return;

                throw vp_error::VpException(vp_error::VpError::UPLOAD_FILE_TO_FDFS_FAILED);
            }

            // 4. 生成文件id 向数据库子新增文件，文件大小 文件类型 上传用户的id 储存路径
            std::string file_id = biteutil::Random::code(uuid_length);
            vp_data::File file;
            file.set_file_id(file_id);
            file.set_uploader_uid(*p_uploader);
            file.set_path(*file_path);
            file.set_size(file_size);
            file.set_mime(file_mime);

            if (!_svc_data->newFileMeta(file))
            {
                // response->set_requestid(rid);
                // response->set_errorcode(-3);
                // response->set_errormsg("文件信息新增失败");
                throw vp_error::VpException(vp_error::VpError::DATABASE_OP_FAILED);
            }

            // 5. 返回响应信息：文件id
            response->set_requestid(rid);
            response->set_errorcode(0);
            response->set_errormsg("operation success");
            auto *result = response->mutable_result();
            result->set_fileid(file_id);
        }
        catch (const vp_error::VpException &e)
        {
            response->set_requestid(rid);
            response->set_errorcode(e.getCode());
            response->set_errormsg(e.what());
        }
    }
    void FileServiceImpl::downloadPhoto(::google::protobuf::RpcController *controller,
                                        const ::api_message::DownloadImageReq *request,
                                        ::api_message::DownloadImageRsp *response,
                                        ::google::protobuf::Closure *done)
    {

        brpc::ClosureGuard done_guard(done);

        // 1. 获取请求元素：文件id 请求id
        const std::string &rid = request->requestid();
        const std::string &file_id = request->fileid();
        try
        {
            // 2. 从数据库通过文件id找到文件信息，（文件id 文件大小 文件类型 上传用户的id 储存路径）
            auto file = _svc_data->getFileMeta(file_id);
            if (!file)
            {
                throw vp_error::VpException(vp_error::VpError::FILE_NOT_EXIST);
            }
            auto file_id = file->file_id();
            auto uploader_uid = file->uploader_uid();
            auto file_path = file->path();
            auto file_size = file->size();
            auto file_mime = file->mime();
            // 3. 通过文件信息中的路径来 从fastdfs 转过来获取文件数据下载到内存中
            std::string path = file->path();
            std::string file_data;
            bool ret = bitefdfs::FDFSClient::download_to_buff(path, file_data);
            if (!ret)
            {
                throw vp_error::VpException(vp_error::VpError::DOWNLOAD_FILE_FROM_FDFS_FAILED);
            }
            // 4， 通过响应数据：文件id 上传者id来 mime 文件大小 文件内容
            response->set_requestid(rid);
            response->set_errorcode(0);
            response->set_errormsg("operation success");
            auto *result = response->mutable_result();
            result->set_fileid(file_id);
            result->set_filedata(file_data);
            result->set_filemime(file_mime);
            result->set_filesize(file_size);
            result->set_uploader(uploader_uid);
        }
        catch (const vp_error::VpException &e)
        {
            response->set_requestid(rid);
            response->set_errorcode(e.getCode());
            response->set_errormsg(e.what());
        }
    }
    void FileServiceImpl::uploadVideo(::google::protobuf::RpcController *controller,
                                      const ::api_message::UploadVideoReq *request,
                                      ::api_message::UploadVideoRsp *response,
                                      ::google::protobuf::Closure *done)
    {
        brpc::ClosureGuard done_guard(done);
        // 1. 获取请求元素：请求id，会话id，（用于获取用户id） 文件数据 文件mime
        const std::string &rid = request->requestid();
        const std::string &sid = request->sessionid();
        auto &file_info = request->fileinfo();
        const std::string &file_data = file_info.filedata();
        const std::string &file_mime = file_info.filemime();
        try
        {
            // 2. 从缓存中它通过会话id查询会话信息们获取用户id（缓存没有命中就从数据库查询）
            auto p_uploader = _svc_data->getSessionUser(sid);
            if (!p_uploader)
            {
                // response->set_errorcode(-1);
                // response->set_errormsg("session not found： " + sid);
                // response->set_requestid(rid);
                // return;

                throw vp_error::VpException(vp_error::VpError::INVAILD_SESSION);
            }
            // 3. 将文件数据上传到fastdfs进行储存，并获取fdfs文件的id--作为储存path

            size_t file_size = file_data.size();
            auto file_path = bitefdfs::FDFSClient::upload_from_buff(file_data);
            if (!file_path)
            {
                // response->set_requestid(rid);
                // response->set_errorcode(-2);
                // response->set_errormsg("文件上传失败");
                // return;

                throw vp_error::VpException(vp_error::VpError::UPLOAD_FILE_TO_FDFS_FAILED);
            }

            // 4. 生成文件id 向数据库子新增文件，文件大小 文件类型 上传用户的id 储存路径
            std::string file_id = biteutil::Random::code(uuid_length);
            vp_data::File file;
            file.set_file_id(file_id);
            file.set_uploader_uid(*p_uploader);
            file.set_path(*file_path);
            file.set_size(file_size);
            file.set_mime(file_mime);

            if (!_svc_data->newFileMeta(file))
            {
                // response->set_requestid(rid);
                // response->set_errorcode(-3);
                // response->set_errormsg("文件信息新增失败");
                throw vp_error::VpException(vp_error::VpError::DATABASE_OP_FAILED);
            }

            // 5. 返回响应信息：文件id
            response->set_requestid(rid);
            response->set_errorcode(0);
            response->set_errormsg("operation success");
            auto *result = response->mutable_result();
            result->set_fileid(file_id);
        }
        catch (const vp_error::VpException &e)
        {
            response->set_requestid(rid);
            response->set_errorcode(e.getCode());
            response->set_errormsg(e.what());
        }
    }

    void FileServiceImpl::downloadVideo(::google::protobuf::RpcController *controller,
                                        const ::api_message::DownloadVideoReq *request,
                                        ::api_message::DownloadVideoRsp *response,
                                        ::google::protobuf::Closure *done)
    {

        // message DownloadVideoReq
        // {
        //     optional string requestId = 1;
        //     optional string sessionId = 2;
        //     FileInfo fileInfo = 3;
        // };

        brpc::ClosureGuard done_guard(done);
        // 1. 获取请求元素：文件id 请求id
        const std::string &rid = request->requestid();
        auto& file_info = request->fileinfo();
        const std::string &file_id = file_info.fileid();
        try
        {
            // 2. 从数据库通过文件id找到文件信息，（文件id 文件大小 文件类型 上传用户的id 储存路径）
            auto file = _svc_data->getFileMeta(file_id);
            if (!file)
            {
                throw vp_error::VpException(vp_error::VpError::FILE_NOT_EXIST);
            }
            auto file_id = file->file_id();
            auto uploader_uid = file->uploader_uid();
            auto file_path = file->path();
            auto file_size = file->size();
            auto file_mime = file->mime();
            // 3. 通过文件信息中的路径来 从fastdfs 转过来获取文件数据下载到内存中
            std::string path = file->path();
            std::string file_data;
            bool ret = bitefdfs::FDFSClient::download_to_buff(path, file_data);
            if (!ret)
            {
                throw vp_error::VpException(vp_error::VpError::DOWNLOAD_FILE_FROM_FDFS_FAILED);
            }
            // 4， 通过响应数据：文件id 上传者id来 mime 文件大小 文件内容
            response->set_requestid(rid);
            response->set_errorcode(0);
            response->set_errormsg("operation success");
            auto *result = response->mutable_result();
            result->set_fileid(file_id);
        }
        catch (const vp_error::VpException &e)
        {
            response->set_requestid(rid);
            response->set_errorcode(e.getCode());
            response->set_errormsg(e.what());
        }
    }
}