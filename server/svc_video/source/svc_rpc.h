#pragma once
#include <bite_scaffold/rpc.h>
#include "svc_data.h"
#include <file.pb.h>
#include <user.pb.h>
#include <base.pb.h>
#include <video.pb.h>

namespace svc_video
{
    class VideoServiceImpl : public api_message::VideoService
    {
    public:
        VideoServiceImpl(SvcData::ptr data) : _svc_data(data) {}

        virtual void newVideo(::google::protobuf::RpcController *controller,
                              const ::api_message::NewVideoReq *request,
                              ::api_message::NewVideoRsp *response,
                              ::google::protobuf::Closure *done)override;
        virtual void removeVideo(::google::protobuf::RpcController *controller,
                                 const ::api_message::RemoveVideoReq *request,
                                 ::api_message::RemoveVideoRsp *response,
                                 ::google::protobuf::Closure *done)override;
        virtual void judgeLike(::google::protobuf::RpcController *controller,
                               const ::api_message::JudgeLikeReq *request,
                               ::api_message::JudgeLikeRsp *response,
                               ::google::protobuf::Closure *done)override;
        virtual void setLike(::google::protobuf::RpcController *controller,
                             const ::api_message::SetLikeReq *request,
                             ::api_message::SetLikeRsp *response,
                             ::google::protobuf::Closure *done)override;
        virtual void setPlay(::google::protobuf::RpcController *controller,
                             const ::api_message::PlayVideoReq *request,
                             ::api_message::PlayVideoRsp *response,
                             ::google::protobuf::Closure *done)override;
        virtual void newBarrage(::google::protobuf::RpcController *controller,
                                const ::api_message::NewBarrageReq *request,
                                ::api_message::NewBarrageRsp *response,
                                ::google::protobuf::Closure *done)override;
        virtual void getBarrage(::google::protobuf::RpcController *controller,
                                const ::api_message::GetBarrageListReq *request,
                                ::api_message::GetBarrageListRsp *response,
                                ::google::protobuf::Closure *done)override;
        virtual void checkVideo(::google::protobuf::RpcController *controller,
                                const ::api_message::CheckVideoReq *request,
                                ::api_message::CheckVideoRsp *response,
                                ::google::protobuf::Closure *done)override;
        virtual void saleVideo(::google::protobuf::RpcController *controller,
                               const ::api_message::SaleVideoReq *request,
                               ::api_message::SaleVideoRsp *response,
                               ::google::protobuf::Closure *done)override;
        virtual void haltVideo(::google::protobuf::RpcController *controller,
                               const ::api_message::HaltVideoReq *request,
                               ::api_message::HaltVideoRsp *response,
                               ::google::protobuf::Closure *done)override;
        virtual void userVideoList(::google::protobuf::RpcController *controller,
                                   const ::api_message::UserVideoListReq *request,
                                   ::api_message::UserVideoListRsp *response,
                                   ::google::protobuf::Closure *done)override;
        virtual void statusVideoList(::google::protobuf::RpcController *controller,
                                     const ::api_message::StatusVideoListReq *request,
                                     ::api_message::StatusVideoListRsp *response,
                                     ::google::protobuf::Closure *done)override;
        virtual void allVideoList(::google::protobuf::RpcController *controller,
                                  const ::api_message::AllVideoListReq *request,
                                  ::api_message::AllVideoListRsp *response,
                                  ::google::protobuf::Closure *done)override;
        virtual void typeVideoList(::google::protobuf::RpcController *controller,
                                   const ::api_message::TypeVideoListReq *request,
                                   ::api_message::TypeVideoListRsp *response,
                                   ::google::protobuf::Closure *done)override;
        virtual void tagVideoList(::google::protobuf::RpcController *controller,
                                  const ::api_message::TagVideoListReq *request,
                                  ::api_message::TagVideoListRsp *response,
                                  ::google::protobuf::Closure *done)override;
        virtual void keyVideoList(::google::protobuf::RpcController *controller,
                                  const ::api_message::KeyVideoListReq *request,
                                  ::api_message::KeyVideoListRsp *response,
                                  ::google::protobuf::Closure *done)override;

    private:
        SvcData::ptr _svc_data;
    };
}