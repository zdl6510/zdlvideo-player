#include "svc_rpc.h"

namespace svc_video
{

    void VideoServiceImpl::newVideo(::google::protobuf::RpcController *controller,
                                    const ::api_message::NewVideoReq *request,
                                    ::api_message::NewVideoRsp *response,
                                    ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();
        const auto &videoInfo = request->videoinfo();
        try
        {
            _svc_data->newVideo(ssid, videoInfo);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("新增视频请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("新增视频请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void VideoServiceImpl::removeVideo(::google::protobuf::RpcController *controller,
                                       const ::api_message::RemoveVideoReq *request,
                                       ::api_message::RemoveVideoRsp *response,
                                       ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();

        try
        {
            // 3. 处理请求
            const auto &vid = request->videoid();
            _svc_data->delVideo(ssid, vid);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("删除视频请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("删除视频请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        // 4.返回响应
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void VideoServiceImpl::
        judgeLike(::google::protobuf::RpcController *controller,
                  const ::api_message::JudgeLikeReq *request,
                  ::api_message::JudgeLikeRsp *response,
                  ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();

        try
        {
            // 3. 处理请求
            const auto &vid = request->videoid();
            auto like = _svc_data->judgeVideo(ssid, vid);
            auto result = response->mutable_result();
            result->set_isliked(like);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("判断点赞视频请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("判断点赞视频请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        // 4.返回响应
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void VideoServiceImpl::
        setLike(::google::protobuf::RpcController *controller,
                const ::api_message::SetLikeReq *request,
                ::api_message::SetLikeRsp *response,
                ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();

        try
        {
            // 3. 处理请求
            const auto &vid = request->videoid();
            _svc_data->likeVideo(ssid, vid);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("点赞视频请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("点赞视频请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        // 4.返回响应
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void VideoServiceImpl::
        setPlay(::google::protobuf::RpcController *controller,
                const ::api_message::PlayVideoReq *request,
                ::api_message::PlayVideoRsp *response,
                ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();

        try
        {
            // 3. 处理请求
            const auto &vid = request->videoid();
            _svc_data->playVideo(ssid, vid);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("播放视频请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("播放视频请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        // 4.返回响应
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void VideoServiceImpl::
        newBarrage(::google::protobuf::RpcController *controller,
                   const ::api_message::NewBarrageReq *request,
                   ::api_message::NewBarrageRsp *response,
                   ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();

        try
        {
            // 3. 处理请求
            const auto &vid = request->videoid();
            const auto &barrageInfo = request->barrageinfo();
            api_message::BarrageInfo info;

            info.CopyFrom(barrageInfo);
            info.set_videoid(vid);
            _svc_data->newBarrage(ssid, info);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("新增弹幕请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("新增弹幕请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        // 4.返回响应
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void VideoServiceImpl::
        getBarrage(::google::protobuf::RpcController *controller,
                   const ::api_message::GetBarrageListReq *request,
                   ::api_message::GetBarrageListRsp *response,
                   ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();
        auto video_id = request->videoid();
        try
        {
            auto barrageList = _svc_data->getBarrage(ssid, video_id);
            auto result = response->mutable_result();
            for (auto &barrage : barrageList)
            {
                auto src = result->add_barragelist();
                src->CopyFrom(barrage);
            }
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取弹幕请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("获取弹幕请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        // 4.返回响应
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void VideoServiceImpl::
        checkVideo(::google::protobuf::RpcController *controller,
                   const ::api_message::CheckVideoReq *request,
                   ::api_message::CheckVideoRsp *response,
                   ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();
        auto video_id = request->videoid();
        try
        {
            auto result = request->checkresult();
            _svc_data->checkVideo(ssid, video_id, result);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("视频审核请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("视频审核请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        // 4.返回响应
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void VideoServiceImpl::
        saleVideo(::google::protobuf::RpcController *controller,
                  const ::api_message::SaleVideoReq *request,
                  ::api_message::SaleVideoRsp *response,
                  ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();
        auto video_id = request->videoid();
        try
        {
            _svc_data->onLineVideo(ssid, video_id);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("上线视频请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("上线视频请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        // 4.返回响应
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void VideoServiceImpl::
        haltVideo(::google::protobuf::RpcController *controller,
                  const ::api_message::HaltVideoReq *request,
                  ::api_message::HaltVideoRsp *response,
                  ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();
        auto video_id = request->videoid();
        try
        {
            _svc_data->offLineVideo(ssid, video_id);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("下线视频请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("下线视频请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        // 4.返回响应
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void VideoServiceImpl::
        userVideoList(::google::protobuf::RpcController *controller,
                      const ::api_message::UserVideoListReq *request,
                      ::api_message::UserVideoListRsp *response,
                      ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();
        auto pageIndex = request->pageindex() - 1;
        auto pageCount = request->pagecount();
        auto lastVideoId = request->lastvideoid();
        std::optional<std::string> uid;
        if (request->has_userid())
            uid = request->userid();
        try
        {
            auto videoList = _svc_data->getUserPageList(ssid, uid, pageIndex, pageCount);
            auto result = response->mutable_result();
            for (auto &video : videoList)
            {
                auto src = result->add_videolist();
                src->CopyFrom(video);
            }
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取用户视频列表请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("获取用户视频列表请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        // 4.返回响应
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void VideoServiceImpl::statusVideoList(::google::protobuf::RpcController *controller,
                                           const ::api_message::StatusVideoListReq *request,
                                           ::api_message::StatusVideoListRsp *response,
                                           ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();
        auto pageIndex = request->pageindex();
        auto pageCount = request->pagecount();
        auto lastVideoId = request->lastvideoid();
        auto status = static_cast<vp_data::VideoStatus>(request->videostatus());
        try
        {
            size_t totalCount;
            auto videoList = _svc_data->getStatusPageList(status, pageIndex, pageCount, totalCount);
            auto result = response->mutable_result();
            result->set_totalcount(totalCount);
            for (auto &video : videoList)
            {
                auto src = result->add_videolist();
                src->CopyFrom(video);
            }
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取状态视频列表请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("获取状态视频列表请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        // 4.返回响应
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void VideoServiceImpl::allVideoList(::google::protobuf::RpcController *controller,
                                        const ::api_message::AllVideoListReq *request,
                                        ::api_message::AllVideoListRsp *response,
                                        ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();
        auto pageIndex = request->pageindex();
        auto pageCount = request->pagecount();
        try
        {
            auto videoList = _svc_data->getMainPageList(pageIndex, pageCount);
            auto result = response->mutable_result();
            for (auto &video : videoList)
            {
                auto src = result->add_videolist();
                src->CopyFrom(video);
            }
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取首页视频列表请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("获取首页视频列表请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        // 4.返回响应
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void VideoServiceImpl::
        typeVideoList(::google::protobuf::RpcController *controller,
                      const ::api_message::TypeVideoListReq *request,
                      ::api_message::TypeVideoListRsp *response,
                      ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();
        auto pageIndex = request->pageindex();
        auto pageCount = request->pagecount();
        auto catgory_id = request->videotype();
        try
        {
            auto videoList = _svc_data->getCatgoryPageList(catgory_id, pageIndex, pageCount);
            auto result = response->mutable_result();
            for (auto &video : videoList)
            {
                auto src = result->add_videolist();
                src->CopyFrom(video);
            }
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取分类视频列表请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("获取分类视频列表请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        // 4.返回响应
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void VideoServiceImpl::
        tagVideoList(::google::protobuf::RpcController *controller,
                     const ::api_message::TagVideoListReq *request,
                     ::api_message::TagVideoListRsp *response,
                     ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();
        auto pageIndex = request->pageindex();
        auto pageCount = request->pagecount();
        auto tag_id = request->videotag();
        try
        {
            auto videoList = _svc_data->getTagPageList(tag_id, pageIndex, pageCount);
            auto result = response->mutable_result();
            for (auto &video : videoList)
            {
                auto src = result->add_videolist();
                src->CopyFrom(video);
            }
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取标签视频列表请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("获取标签视频列表请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        // 4.返回响应
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void VideoServiceImpl::
        keyVideoList(::google::protobuf::RpcController *controller,
                     const ::api_message::KeyVideoListReq *request,
                     ::api_message::KeyVideoListRsp *response,
                     ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid = request->sessionid();
        auto pageIndex = request->pageindex();
        auto pageCount = request->pagecount();
        auto searchKey = request->searchkey();
        try
        {
            auto videoList = _svc_data->getSearchPageList(searchKey, pageIndex, pageCount);
            auto result = response->mutable_result();
            for (auto &video : videoList)
            {
                auto src = result->add_videolist();
                src->CopyFrom(video);
            }
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取标搜索视频列表请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("获取搜索视频列表请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        // 4.返回响应
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
}