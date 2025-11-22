#include "svc_rpc.h"
#include <brpc/closure_guard.h>
#include <message.pb.h>

namespace svc_user
{
    using string = std::string;

    UserServiceImpl::UserServiceImpl(SvcData::ptr &svc_data, bitemq::Publisher::ptr &publisher, bitecode::MailClient::ptr &mail_client)
        : _svc_data(svc_data), _publisher(publisher), _mail_client(mail_client)
    {
    }

    void UserServiceImpl::tempLogin(::google::protobuf::RpcController *controller,
                                    const ::api_message::TempLoginReq *request,
                                    ::api_message::TempLoginRsp *response,
                                    ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id
        auto &rid = request->requestid();
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        std::string ssid;
        try
        {
            // 3. 为客户端创建临时会话， 并返回会话id
            ssid = _svc_data->tempLogin();
            // 4. 组织响应 将会话id返回给客户端
            auto result = response->mutable_result();
            result->set_sessionid(ssid);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("临时登录请求失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("临时登录请求失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
    }
    void UserServiceImpl::sessionLogin(::google::protobuf::RpcController *controller,
                                       const ::api_message::SessionReq *request,
                                       ::api_message::SessionLoginRsp *response,
                                       ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        // 2. 提取请求要素请求id 会话id
        auto &rid = request->requestid();
        auto &ssid = request->sessionid();

        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        try
        {
            // 获取会话信息 获取会话是否是临时会话的结果
            auto ret = _svc_data->sessionLogin(ssid);
            auto result = response->mutable_result();
            if (ret) DBG("是临时用户");
            else DBG("不是临时用户");
            result->set_isguest(ret);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("会话登录数据处理异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("会话登录数据处理异常, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("session 登录处理完毕！！");
    }
    void UserServiceImpl::getCode(::google::protobuf::RpcController *controller,
                                  const ::api_message::GetCodeReq *request,
                                  ::api_message::GetCodeRsp *response,
                                  ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id
        auto &rid = request->requestid();
        auto &ssid = request->sessionid();
        auto email = request->email();
        try
        {
            // 1. 生成验证码Id & 验证码, 添加缓存管理
            std::string code_id, code;
            _svc_data->getVCode(ssid, code_id, code);

            // 2. 通过邮箱客户端向右互发送验证码
            if (!_mail_client->send(email, code))
            {
                throw vp_error::VPException(vp_error::VpError::MAIL_CODE_ERROR);
            }
            // 3. 组织相应向响应中填充信息
            auto result = response->mutable_result();
            result->set_codeid(code_id);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("验证码数据处理失败, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("验证码数据处理失败, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("验证码处理成功！");
    }
    void UserServiceImpl::vcodeLogin(::google::protobuf::RpcController *controller,
                                     const ::api_message::CodeLoginReq *request,
                                     ::api_message::CodeLoginRsp *response,
                                     ::google::protobuf::Closure *done)

    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id 邮箱 验证码Id 验证码
        auto &rid = request->requestid();
        auto &ssid = request->sessionid();
        const auto &email = request->email();
        const auto &code = request->verifycode();
        const auto &code_id = request->codeid();
        try
        {
            _svc_data->regOrLogin(ssid, code_id,
                                  code, email);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("验证码登录异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("验证码登录异常, {}-{}", ssid, e.what());

            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("验证码登录完成");
    }
    void UserServiceImpl::passwdLogin(::google::protobuf::RpcController *controller,
                                      const ::api_message::PasswordLoginReq *request,
                                      ::api_message::PasswordLoginRsp *response,
                                      ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id 用户名 密码

        auto &rid = request->requestid();
        auto &ssid = request->sessionid();
        const string &username = request->username();
        const string &passwd = request->password();

        try
        {
            _svc_data->normalLogin(ssid, username, passwd);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("密码登录数据处理异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("密码登录数据处理异常, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("密码登录成功");
    }
    void UserServiceImpl::logout(::google::protobuf::RpcController *controller,
                                 const ::api_message::LogoutReq *request,
                                 ::api_message::LogoutRsp *response,
                                 ::google::protobuf::Closure *done)

    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id 用户名 密码

        auto &rid = request->requestid();
        auto &ssid = request->sessionid();

        try
        {
            auto new_session = _svc_data->logout(ssid);
            auto result = response->mutable_result();
            result->set_sessionid(new_session);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("退出登录数据处理异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("退出登录数据处理异常, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("退出登录成功");
    }
    void UserServiceImpl::setAvatar(::google::protobuf::RpcController *controller,
                                    const ::api_message::SetAvatarReq *request,
                                    ::api_message::SetAvatarRsp *response,
                                    ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id  头像文件Id

        auto &rid = request->requestid();
        auto &ssid = request->sessionid();
        auto &file_id = request->fileid();
        try
        {
            // 1. 数据处理
            auto old_avatar = _svc_data->setAvatar(ssid, file_id);
            if (old_avatar)
            {
                // 2. 发布文件删除消息
                api_message::DeleteFileMsg message;
                message.add_file_id(*old_avatar);
                if (!_publisher->publish(message.SerializeAsString()))
                {
                    throw vp_error::VpError::MQ_OP_FAILED;
                }
            }
        }
        catch (const vp_error::VPException &e)
        {
            ERR("更换头像数据处理异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("更换头像数据处理异常, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("更换头像成功");
    }
    void UserServiceImpl::setNickname(::google::protobuf::RpcController *controller,
                                      const ::api_message::SetNicknameReq *request,
                                      ::api_message::SetNicknameRsp *response,
                                      ::google::protobuf::Closure *done)

    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id  头像文件Id

        auto &rid = request->requestid();
        auto &ssid = request->sessionid();
        auto &nickname = request->nickname();
        try
        {
            _svc_data->setNickname(ssid, nickname);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("设置昵称数据处理异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("设置昵称数据处理异常, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("设置昵称成功");
    }
    void UserServiceImpl::setPassword(::google::protobuf::RpcController *controller,
                                      const ::api_message::SetPasswordReq *request,
                                      ::api_message::SetPasswordRsp *response,
                                      ::google::protobuf::Closure *done)
    {

        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id  头像文件Id

        auto &rid = request->requestid();
        auto &ssid = request->sessionid();
        auto &passwd = request->password();
        try
        {
            _svc_data->setPassword(ssid, passwd);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("设置密码数据处理异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("设置密码数据处理异常, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("设置密码成功");
    }
    void UserServiceImpl::setStatus(::google::protobuf::RpcController *controller,
                                    const ::api_message::SetUserStatusReq *request,
                                    ::api_message::SetUserStatusRsp *response,
                                    ::google::protobuf::Closure *done)

    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id  status

        auto &rid = request->requestid();
        auto &ssid = request->sessionid();
        auto &uid = request->userid();
        auto status = request->status();
        try
        {
            _svc_data->setStatus(ssid, uid, static_cast<vp_data::UserStatus>(status));
        }
        catch (const vp_error::VPException &e)
        {
            ERR("设置用户状态数据处理异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("设置用户状态数据处理异常, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("设置用户状态成功");
    }
    void UserServiceImpl::getUserInfo(::google::protobuf::RpcController *controller,
                                      const ::api_message::GetUserInfoReq *request,
                                      ::api_message::GetUserInfoRsp *response,
                                      ::google::protobuf::Closure *done)
    {
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id  userid(可能会不存在)

        auto &rid = request->requestid();
        auto &ssid = request->sessionid();
        std::optional<std::string> uid;
        if (request->has_userid())
        {
            uid = request->userid();
        }
        try
        {
            // 1. 数据处理
            auto user = _svc_data->getUser(ssid, uid);

            // 2. 组织相应结果
            auto result = response->mutable_result();
            auto user_info = result->mutable_userinfo();

            //  optional string userId = 1;
            // optional string nickname = 2;
            // repeated RoleType roleType = 3;
            // repeated IdentifyType identifyType = 4;
            // optional int32 likeCount = 5;
            // optional int32 payCount = 6;
            // optional int32 followedCount = 7;
            // optional int32 followerCount = 8;
            // optional UserStatus userStatus = 9;
            // optional FollowStatus isFollowing = 10;
            // optional string userMemo = 11;
            // optional string userCtime  = 12;
            // optional string avatarFileId = 13;
            user_info->set_userid(user->user->user_id());
            user_info->set_nickname(user->user->nickname());
            // 设置身份角色信息
            for (auto &x : user->uirs)
            {
                user_info->add_roletype(static_cast<api_message::RoleType>(x.role_type()));
                user_info->add_identifytype(static_cast<api_message::IdentifyType>(x.identify_type()));
            }
            user_info->set_likecount(user->count->vlike_count);
            user_info->set_paycount(user->count->vplay_count);
            user_info->set_followedcount(user->count->followed_count);
            user_info->set_followercount(user->count->follower_count);
            user_info->set_userstatus(static_cast<api_message::UserStatus>(user->user->status()));
            if (user->isFollowing)
                user_info->set_isfollowing(*user->isFollowing); // 如果获取的是自己的信息就不需要进行设置
            if (user->user->remark())
                user_info->set_usermemo(*user->user->remark());
            user_info->set_userctime(boost::posix_time::to_simple_string(user->user->register_time()));
            if (user->user->avatar_id())
                user_info->set_avatarfileid(*user->user->avatar_id());
            //
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取用户信息数据处理异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("获取用户信息数据处理异常, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("获取用户信息状态成功");
    }
    void UserServiceImpl::newAttention(::google::protobuf::RpcController *controller,
                                       const ::api_message::NewFollowReq *request,
                                       ::api_message::NewFollowRsp *response,
                                       ::google::protobuf::Closure *done)

    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id  用户id

        auto &rid = request->requestid();
        auto &ssid = request->sessionid();
        auto &uid = request->userid();
        try
        {
            _svc_data->newFollow(ssid, uid);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("新增关注数据处理异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("新增关注数据处理异常, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("新增关注成功");
    }
    void UserServiceImpl::delAttention(::google::protobuf::RpcController *controller,
                                       const ::api_message::DelFollowReq *request,
                                       ::api_message::DelFollowRsp *response,
                                       ::google::protobuf::Closure *done)
    {

        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id  用户id

        auto &rid = request->requestid();
        auto &ssid = request->sessionid();
        auto &uid = request->userid();
        try
        {
            _svc_data->delFollow(ssid, uid);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("取消关注数据处理异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("取消关注数据处理异常, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("取消关注成功");
    }
    void UserServiceImpl::newAdministrator(::google::protobuf::RpcController *controller,
                                           const ::api_message::NewAdminReq *request,
                                           ::api_message::NewAdminRsp *response,
                                           ::google::protobuf::Closure *done)
    {

        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id  管理员信息

        auto &rid = request->requestid();

        auto &ssid = request->sessionid();
        auto admin_info = request->userinfo();
        try
        {
            _svc_data->newAdmin(ssid, admin_info);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("新增管理员数据处理异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("新增管理员数据处理异常, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("新增管理员成功");
    }
    void UserServiceImpl::delAdministrator(::google::protobuf::RpcController *controller,
                                           const ::api_message::DelAdminReq *request,
                                           ::api_message::DelAdminRsp *response,
                                           ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id  获取管理员id
        auto &rid = request->requestid();
        auto &ssid = request->sessionid();
        auto uid = request->userid();

        try
        {
            _svc_data->delAdmin(ssid, uid);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("删除管理员数据处理异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("删除管理员数据处理异常, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("删除管理员成功");
    }

    void UserServiceImpl::setAdministrator(::google::protobuf::RpcController *controller,
                                           const ::api_message::SetAdminReq *request,
                                           ::api_message::SetAdminRsp *response,
                                           ::google::protobuf::Closure *done)
    {

        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id  获取管理员id
        auto &rid = request->requestid();
        auto &ssid = request->sessionid();
        auto adminInfo = request->userinfo();

        try
        {
            _svc_data->setAdmin(ssid, adminInfo);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("设置管理员数据处理异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("设置管理员数据处理异常, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("设置管理员成功");
    }
    void UserServiceImpl::getAdminByEmail(::google::protobuf::RpcController *controller,
                                          const ::api_message::GetAdminReq *request,
                                          ::api_message::GetAdminRsp *response,
                                          ::google::protobuf::Closure *done)
    {
        // 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id  获取管理员id
        auto &rid = request->requestid();
        auto &ssid = request->sessionid();
        auto &email = request->email();

        try
        {
            auto user = _svc_data->getAdmin(ssid, email);
            auto admin_info = response->mutable_result()->mutable_userinfo();
            admin_info->set_userid(user->user->user_id());
            admin_info->set_nickname(user->user->nickname());
            admin_info->add_roletype(static_cast<api_message::RoleType>(user->role_type));
            admin_info->set_userstatus(static_cast<api_message::UserStatus>(user->user->status()));
            if (user->user->remark())
                admin_info->set_usermemo(*user->user->remark());
            admin_info->set_email(user->user->email());
        }
        catch (const vp_error::VPException &e)
        {
            ERR("通过邮箱获取管理员数据处理异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("通过邮箱获取管理员数据处理异常, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("通过邮箱获取管理员成功");
    }
    void UserServiceImpl::getAdminListByStatus(::google::protobuf::RpcController *controller,
                                               const ::api_message::GetAdminListReq *request,
                                               ::api_message::GetAdminListRsp *response,
                                               ::google::protobuf::Closure *done)
    {

        // / 1. 使用done管理器，对done进行管理在函数结束时进行done->Run(), 表示rpc运行
        brpc::ClosureGuard done_guard(done);
        vp_error::VpError res_status_code = vp_error::VpError::SUCCESS;
        // 2. 提取请求要素请求id 会话id  获取管理员id
        auto &rid = request->requestid();
        auto &ssid = request->sessionid();
        auto userStatus = request->userstatus();
        auto pageIndex = request->pageindex();
        auto pageCount = request->pagecount();

        try
        {
            auto result = response->mutable_result();
            auto userList = result->mutable_userlist();

            auto list = _svc_data->getAdminList(ssid, static_cast<vp_data::UserStatus>(userStatus), pageIndex, pageCount);
            result->set_totalcount(list->total);
            for (auto &user : list->list)
            {
                api_message::AdminInfo admin;
                admin.set_email(user.user->email());
                admin.set_nickname(user.user->nickname());
                admin.add_roletype(static_cast<api_message::RoleType>(user.role_type));
                admin.set_userstatus(static_cast<api_message::UserStatus>(user.user->status()));
                if (user.user->remark())
                    admin.set_usermemo(*user.user->remark());
                admin.set_userid(user.user->user_id());
                userList->AddAllocated(&admin);
            }
        }
        catch (const vp_error::VPException &e)
        {
            ERR("通过状态获取管理员列表数据处理异常, {}-{}", ssid, e.what());
            res_status_code = e.errCode();
        }
        catch (const std::exception &e)
        {
            ERR("通过状态获取管理员列表数据处理异常, {}-{}", ssid, e.what());
            res_status_code = vp_error::VpError::SERVER_INERNAL_ERROR;
        }
        response->set_requestid(rid);
        response->set_errorcode(static_cast<int>(res_status_code));
        response->set_errormsg(vp_error::vp_error_to_string(res_status_code));
        DBG("通过状态获取管理员列表成功");
    }
}