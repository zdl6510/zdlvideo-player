#pragma once
#include <file.pb.h>
#include <base.pb.h>
#include "svc_data.h"


namespace svc_file
{
    class FileServiceImpl : public api_message::file_service
    {
    public:
        FileServiceImpl(const svc_file::SVCData::ptr& _svc_data);
        virtual void uploadPhoto(::google::protobuf::RpcController *controller,
                                 const ::api_message::UploadImageReq *request,
                                 ::api_message::UploadImageRsp *response,
                                 ::google::protobuf::Closure *done);
        virtual void downloadPhoto(::google::protobuf::RpcController *controller,
                                   const ::api_message::DownloadImageReq *request,
                                   ::api_message::DownloadImageRsp *response,
                                   ::google::protobuf::Closure *done);
        virtual void uploadVideo(::google::protobuf::RpcController *controller,
                                 const ::api_message::UploadVideoReq *request,
                                 ::api_message::UploadVideoRsp *response,
                                 ::google::protobuf::Closure *done);
        virtual void downloadVideo(::google::protobuf::RpcController *controller,
                                   const ::api_message::DownloadVideoReq *request,
                                   ::api_message::DownloadVideoRsp *response,
                                   ::google::protobuf::Closure *done);

    private:
        SVCData::ptr _svc_data;
        static const size_t uuid_length;
    };
}