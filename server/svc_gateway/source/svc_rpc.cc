#include "svc_rpc.h"
#include <google/protobuf/util/json_util.h>
namespace svc_gateway
{

    void HttpServiceImpl::tempLogin(::google::protobuf::RpcController *controller,
                                    const ::api_message::TempLoginReq *request,
                                    ::api_message::TempLoginRsp *response,
                                    ::google::protobuf::Closure *done)
    {

        DBG("recive a templogin request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）

            // 2. 提取http url （临时用户不需要）

            // 3. 进行客户端请求

            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("tempLogin failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.tempLogin(ctnl, request, response, closure);
            DBG("tempLogin success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("tempLogin exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::sessionLogin(::google::protobuf::RpcController *controller,
                                       const ::api_message::SessionReq *request,
                                       ::api_message::SessionLoginRsp *response,
                                       ::google::protobuf::Closure *done)
    {

        DBG("recive a sessionlogin request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("sessionLogin failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.sessionLogin(ctnl, request, response, closure);
            DBG("sessionLogin success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("sessionLogin exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::getCode(::google::protobuf::RpcController *controller,
                                  const ::api_message::GetCodeReq *request,
                                  ::api_message::GetCodeRsp *response,
                                  ::google::protobuf::Closure *done)
    {
        DBG("recive a getCode request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("getCode failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.getCode(ctnl, request, response, closure);
            DBG("getCode success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("getCode exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::vcodeLogin(::google::protobuf::RpcController *controller,
                                     const ::api_message::CodeLoginReq *request,
                                     ::api_message::CodeLoginRsp *response,
                                     ::google::protobuf::Closure *done)
    {

        DBG("recive a vcodeLogin request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("getCode failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.vcodeLogin(ctnl, request, response, closure);
            DBG("vcodeLogin success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("vcodeLogin exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::passwdLogin(::google::protobuf::RpcController *controller,
                                      const ::api_message::PasswordLoginReq *request,
                                      ::api_message::PasswordLoginRsp *response,
                                      ::google::protobuf::Closure *done)
    {
        DBG("recive a passwdLogin request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("getCode failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.passwdLogin(ctnl, request, response, closure);
            DBG("passwdLogin success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("passwdLogin exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::logout(::google::protobuf::RpcController *controller,
                                 const ::api_message::LogoutReq *request,
                                 ::api_message::LogoutRsp *response,
                                 ::google::protobuf::Closure *done)
    {

        DBG("recive a logout request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("getCode failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.logout(ctnl, request, response, closure);
            DBG("logout success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("logout exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::setAvatar(::google::protobuf::RpcController *controller,
                                    const ::api_message::SetAvatarReq *request,
                                    ::api_message::SetAvatarRsp *response,
                                    ::google::protobuf::Closure *done)
    {

        DBG("recive a setAvatar request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("setAvatar failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.setAvatar(ctnl, request, response, closure);
            DBG("setAvatar success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("setAvatar exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::setNickname(::google::protobuf::RpcController *controller,
                                      const ::api_message::SetNicknameReq *request,
                                      ::api_message::SetNicknameRsp *response,
                                      ::google::protobuf::Closure *done)
    {

        DBG("recive a setNickname request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("getCode failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.setNickname(ctnl, request, response, closure);
            DBG("setNickname success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("setNickname exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::setPassword(::google::protobuf::RpcController *controller,
                                      const ::api_message::SetPasswordReq *request,
                                      ::api_message::SetPasswordRsp *response,
                                      ::google::protobuf::Closure *done)
    {
        DBG("recive a setPassword request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("setPassword failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.setPassword(ctnl, request, response, closure);
            DBG("setPassword success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("setPassword exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::setStatus(::google::protobuf::RpcController *controller,
                                    const ::api_message::SetUserStatusReq *request,
                                    ::api_message::SetUserStatusRsp *response,
                                    ::google::protobuf::Closure *done)
    {

        DBG("recive a setStatus request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("setStatus failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.setStatus(ctnl, request, response, closure);
            DBG("setStatus success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("setStatus exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::getUserInfo(::google::protobuf::RpcController *controller,
                                      const ::api_message::GetUserInfoReq *request,
                                      ::api_message::GetUserInfoRsp *response,
                                      ::google::protobuf::Closure *done)
    {

        DBG("recive a getUserInfo request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("getUserInfo failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.getUserInfo(ctnl, request, response, closure);
            DBG("getUserInfo success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("getUserInfo exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::newAttention(::google::protobuf::RpcController *controller,
                                       const ::api_message::NewFollowReq *request,
                                       ::api_message::NewFollowRsp *response,
                                       ::google::protobuf::Closure *done)
    {

        DBG("recive a newAttention request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("getUserInfo failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.newAttention(ctnl, request, response, closure);
            DBG("newAttention success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("newAttention exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::delAttention(::google::protobuf::RpcController *controller,
                                       const ::api_message::DelFollowReq *request,
                                       ::api_message::DelFollowRsp *response,
                                       ::google::protobuf::Closure *done)
    {
        DBG("recive a delAttention request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("delAttention failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.delAttention(ctnl, request, response, closure);
            DBG("delAttention success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("delAttention exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::newAdministrator(::google::protobuf::RpcController *controller,
                                           const ::api_message::NewAdminReq *request,
                                           ::api_message::NewAdminRsp *response,
                                           ::google::protobuf::Closure *done)
    {

        DBG("recive a newAdministrator request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("newAdministrator failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.newAdministrator(ctnl, request, response, closure);
            DBG("newAdministrator success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("delAttention exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::delAdministrator(::google::protobuf::RpcController *controller,
                                           const ::api_message::DelAdminReq *request,
                                           ::api_message::DelAdminRsp *response,
                                           ::google::protobuf::Closure *done)
    {

        DBG("recive a delAdministrator request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("delAdministrator failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.delAdministrator(ctnl, request, response, closure);
            DBG("delAdministrator success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("delAdministrator exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::setAdministrator(::google::protobuf::RpcController *controller,
                                           const ::api_message::SetAdminReq *request,
                                           ::api_message::SetAdminRsp *response,
                                           ::google::protobuf::Closure *done)
    {
        DBG("recive a setAdministrator request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("setAdministrator failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.setAdministrator(ctnl, request, response, closure);
            DBG("setAdministrator success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("setAdministrator exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::getAdminByEmail(::google::protobuf::RpcController *controller,
                                          const ::api_message::GetAdminReq *request,
                                          ::api_message::GetAdminRsp *response,
                                          ::google::protobuf::Closure *done)
    {

        DBG("recive a getAdminByEmail request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("getAdminByEmail failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.getAdminByEmail(ctnl, request, response, closure);
            DBG("getAdminByEmail success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("setAdministrator exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::getAdminListByStatus(::google::protobuf::RpcController *controller,
                                               const ::api_message::GetAdminListReq *request,
                                               ::api_message::GetAdminListRsp *response,
                                               ::google::protobuf::Closure *done)
    {
        DBG("recive a getAdminListByStatus request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_user_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("getAdminListByStatus failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::UserService_Stub stub(channel.get());
            stub.getAdminListByStatus(ctnl, request, response, closure);
            DBG("getAdminListByStatus success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("getAdminListByStatus exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::uploadPhoto(::google::protobuf::RpcController *controller,
                                      const ::api_message::HttpUploadImageReq *request,
                                      ::api_message::HttpUploadImageRsp *response,
                                      ::google::protobuf::Closure *done)
    {

        //1. 提取会话ID（临时用户登录不需要），提取HTTP请求的URI，进行客户端请求鉴权
        brpc::Controller* http_cntl = (brpc::Controller*)controller;
        std::string uri = http_cntl->http_request().uri().path();
        const std::string *ssid = http_cntl->http_request().uri().GetQuery("sessionId");
        const std::string *rid = http_cntl->http_request().uri().GetQuery("requestId");
        try {
            if (!ssid) {
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            _svc_data->judgePermission(*ssid, uri);
            //2. 从请求正文中提取文件数据，从请求头部中提取正文类型mime
            std::string mime = http_cntl->http_request().content_type();
            auto &body = http_cntl->request_attachment();
            //3. 根据HTTP请求中提取到的信息，组织rpc请求对象
            api_message::UploadImageReq *rpc_req = new api_message::UploadImageReq;
            api_message::UploadImageRsp *rpc_rsp = new api_message::UploadImageRsp;
            if (rid) rpc_req->set_requestid(*rid);
            rpc_req->set_sessionid(*ssid);
            auto file_info = rpc_req->mutable_fileinfo();
            file_info->set_filemime(mime);
            file_info->set_filedata(body.to_string());
            //4. 获取子服务信道，向子服务转发请求（异步处理过程，需要先提前编写并设定响应回调函数--内部就是将响应转发给客户端即可）
            biterpc::ChannelPtr channel = _channels->getNode(_file_svc_name);
            if (!channel) throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            brpc::Controller* cntl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=](){
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> cntl_guard(cntl);
                std::unique_ptr<api_message::UploadImageReq> req_guard(rpc_req);
                std::unique_ptr<api_message::UploadImageRsp> rsp_guard(rpc_rsp);
                if (cntl->Failed() || rpc_rsp->errorcode() != (int)vp_error::VpError::SUCCESS) {
                    //将rpc响应，转换成为http响应，发送给客户端
                    ERR("上传图片请求失败!");
                    http_cntl->http_response().set_status_code(500);
                    return ;
                }
                http_cntl->http_response().set_status_code(200);
                http_cntl->http_response().set_content_type("application/json");
                //应该将子服务响应的数据，先转换为json格式的字符串，再设置到http响应正文中
                std::string json_str;
                google::protobuf::util::MessageToJsonString(*rpc_rsp, &json_str);
                http_cntl->response_attachment().append(json_str);
            });
            api_message::FileService_Stub stub(channel.get());
            stub.uploadPhoto(cntl, rpc_req, rpc_rsp, closure);
        } catch (const vp_error::VPException& e) {
            ERR("上传图片失败!");
            brpc::ClosureGuard done_guard(done);
            api_message::UploadImageRsp rsp;
            if (rid) rsp.set_requestid(*rid);
            rsp.set_errorcode((int)e.errCode());
            rsp.set_errormsg(e.what());
            http_cntl->http_response().set_status_code(500);
            http_cntl->http_response().set_content_type("application/json");
            http_cntl->response_attachment().append(rsp.SerializeAsString());
        }
    }
    void HttpServiceImpl::downloadPhoto(::google::protobuf::RpcController *controller,
                                        const ::api_message::HttpDownloadImageReq *request,
                                        ::api_message::HttpDownloadImageRsp *response,
                                        ::google::protobuf::Closure *done)
    {
        DBG("recive a downloadPhoto request");
        brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
        auto rid = http_cntl->http_request().uri().GetQuery("requestId");
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto url = http_cntl->http_request().uri().path();
            auto ssid = http_cntl->http_request().uri().GetQuery("sessionId");
            if (!ssid)
                throw vp_error::VPException(vp_error::VpError::INVALID_SESSION);
            _svc_data->judgePermission(*ssid, url);
            // 2. 根据请求正文中的文件数据，提取下载文件的文件id
            auto file_id = http_cntl->http_request().uri().GetQuery("fileId");
            if (!file_id)
                throw vp_error::VPException(vp_error::VpError::CLIENT_REQUEST_PARAM_ERROR);

            // 3. 根据http请求的中提取到的文件信息 组织rpc请求对象
            api_message::DownloadImageReq *rpc_req = new api_message::DownloadImageReq;
            auto rpc_rsp = new api_message::DownloadImageRsp;
            if (rid)
                rpc_req->set_requestid(*rid);
            rpc_req->set_sessionid(*ssid);
            rpc_req->set_fileid(*file_id);

            // 4. 发起请求
            auto channel = _channels->getNode(_file_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                std::unique_ptr<api_message::DownloadImageReq> req_guard(rpc_req);
                std::unique_ptr<api_message::DownloadImageRsp> rsp_guard(rpc_rsp);
                if (ctnl->Failed() || static_cast<vp_error::VpError>(rpc_rsp->errorcode()) != vp_error::VpError::SUCCESS){
                    ERR("downloadPhoto failed!");
                    http_cntl->http_response().set_status_code(500);
                    return ;
                } 
                http_cntl->http_response().set_status_code(200);
                // 返回的格式是json字符串
                http_cntl->http_response().set_content_type(rpc_rsp->result().filemime());
                http_cntl->response_attachment().append(rpc_rsp->result().filedata()); });

            api_message::FileService_Stub stub(channel.get());
            stub.downloadPhoto(ctnl, rpc_req, rpc_rsp, closure);
            DBG("downloadPhoto success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("downloadPhoto exception : {}", e.what());
            api_message::DownloadImageRsp rsp;
            rsp.set_errorcode(static_cast<int>(e.errCode()));
            rsp.set_errormsg(e.what());
            rsp.set_requestid(*rid);
            http_cntl->http_response().set_status_code(500);
            http_cntl->response_attachment().append(rsp.SerializeAsString());
            http_cntl->http_response().set_content_type("application/json");
        }
    }
    void HttpServiceImpl::uploadVideo(::google::protobuf::RpcController *controller,
                                      const ::api_message::HttpUploadVideoReq *request,
                                      ::api_message::HttpUploadVideoRsp *response,
                                      ::google::protobuf::Closure *done)
    {

        brpc::ClosureGuard done_guard(done);
        //1. 提取会话ID（临时用户登录不需要），提取HTTP请求的URI，进行客户端请求鉴权
        brpc::Controller* http_cntl = (brpc::Controller*)controller;
        std::string uri = http_cntl->http_request().uri().path();
        const std::string *ssid = http_cntl->http_request().uri().GetQuery("sessionId");
        const std::string *rid = http_cntl->http_request().uri().GetQuery("requestId");
        try {
            if (!ssid) {
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            _svc_data->judgePermission(*ssid, uri);
            //2. 从请求正文中提取文件数据，从请求头部中提取正文类型mime
            std::string mime = http_cntl->http_request().content_type();
            auto &body = http_cntl->request_attachment();
            //3. 根据HTTP请求中提取到的信息，组织rpc请求对象
            api_message::UploadVideoReq rpc_req;
            api_message::UploadVideoRsp rpc_rsp;
            if (rid) rpc_req.set_requestid(*rid);
            rpc_req.set_sessionid(*ssid);
            auto file_info = rpc_req.mutable_fileinfo();
            file_info->set_filemime(mime);
            file_info->set_filedata(body.to_string());
            //4. 获取子服务信道，向子服务转发请求（异步处理过程，需要先提前编写并设定响应回调函数--内部就是将响应转发给客户端即可）
            // 改用HTTP协议进行大数据传输 --- 也就是这里不能再直接获取通信信道，而是获取一个服务节点地址，然后创建HTTP协议信道发起HTTP请求
            auto node_addr = _channels->getNodeAddr(_file_svc_name);
            if (!node_addr) throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            //创建HTTP协议信道
            brpc::ChannelOptions options;
            options.protocol = brpc::PROTOCOL_HTTP;
            options.timeout_ms = 300000;
            brpc::Channel channel;
            channel.Init(node_addr->c_str(), &options);

            //填充HTTP请求信息
            brpc::Controller cntl;
            cntl.http_request().set_method(brpc::HTTP_METHOD_POST);//设置请求方法
            cntl.http_request().uri().set_path("/FileService/uploadVideo"); // 设置请求资源路径 -- 要与服务端对应的服务接口名称对应起来
            cntl.http_request().SetHeader("Content-Type", "application/protobuf");
            cntl.request_attachment().append(rpc_req.SerializeAsString());
            channel.CallMethod(nullptr, &cntl, nullptr, nullptr, nullptr);
            if (cntl.Failed() == true){
                throw vp_error::VPException(vp_error::VpError::RPC_REQUEST_FAILED);
            }
            //判断响应状态码
            if (cntl.http_response().status_code() != 200) {
                throw vp_error::VPException(vp_error::VpError::RPC_REQUEST_FAILED);
            }
            //对响应正文进行反序列化
            bool ret = rpc_rsp.ParseFromString(cntl.response_attachment().to_string());
            if (ret == false) {
                throw vp_error::VPException(vp_error::VpError::RPC_REQUEST_FAILED);
            }
            http_cntl->http_response().set_status_code(200);
            http_cntl->http_response().set_content_type("application/json");
            //应该将子服务响应的数据，先转换为json格式的字符串，再设置到http响应正文中
            std::string json_str;
            google::protobuf::util::MessageToJsonString(rpc_rsp, &json_str);
            http_cntl->response_attachment().append(json_str);
            DBG("视频上传请求完毕");
        } catch (const vp_error::VPException& e) {
            ERR("上传视频失败!");
            api_message::UploadImageRsp rsp;
            if (rid) rsp.set_requestid(*rid);
            rsp.set_errorcode((int)e.errCode());
            rsp.set_errormsg(e.what());
            http_cntl->http_response().set_status_code(500);
            http_cntl->http_response().set_content_type("application/json");
            http_cntl->response_attachment().append(rsp.SerializeAsString());
        }
    }
    void HttpServiceImpl::downloadVideo(::google::protobuf::RpcController *controller,
                                        const ::api_message::HttpDownloadVideoReq *request,
                                        ::api_message::HttpDownloadVideoRsp *response,
                                        ::google::protobuf::Closure *done)
    {

        // DBG("recive a downloadVideo request");
        // brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
        // auto rid = http_cntl->http_request().uri().GetQuery("requestId");
        // auto url = http_cntl->http_request().uri().path();
        // auto ssid = http_cntl->http_request().uri().GetQuery("sessionId");
        // try
        // {
        //     // 1. 提取会话id （临时用户不需要）

        //     if (!ssid)
        //         throw vp_error::VPException(vp_error::VpError::INVALID_SESSION);
        //     _svc_data->judgePermission(*ssid, url);
        //     // 2. 根据请求正文中的文件数据，提取下载文件的文件id
        //     auto file_id = http_cntl->http_request().uri().GetQuery("fileId");
        //     if (!file_id)
        //         throw vp_error::VPException(vp_error::VpError::CLIENT_REQUEST_PARAM_ERROR);

        //     // 3. 根据http请求的中提取到的文件信息 组织rpc请求对象
        //     auto rpc_req = new api_message::DownloadVideoReq;
        //     auto rpc_rsp = new api_message::DownloadVideoRsp;
        //     if (rid)
        //         rpc_req->set_requestid(*rid);
        //     rpc_req->set_sessionid(*ssid);
        //     rpc_req->set_fileid(*file_id);

        //     // 4. 发起请求
        //     auto channel = _channels->getNode(_file_svc_name);
        //     if (!channel)
        //     {
        //         throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
        //     }
        //     auto ctnl = new brpc::Controller;
        //     auto closure = biterpc::ClosureFactory::create([=]()
        //                                                    {
        //         brpc::ClosureGuard done_guard(done);
        //         std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
        //         std::unique_ptr<api_message::DownloadVideoReq> req_guard(rpc_req);
        //         std::unique_ptr<api_message::DownloadVideoRsp> rsp_guard(rpc_rsp);
        //         if (ctnl->Failed() || static_cast<vp_error::VpError>(rpc_rsp->errorcode()) != vp_error::VpError::SUCCESS){
        //             ERR("downloadVideo failed!");
        //             http_cntl->http_response().set_status_code(500);
        //             return ;
        //         }
        //         http_cntl->http_response().set_status_code(200);
        //         // 返回的格式是json字符串
        //         http_cntl->http_response().set_content_type(rpc_rsp->result().filemime());
        //         http_cntl->response_attachment().append(rpc_rsp->result().filedata()); });

        //     api_message::FileService_Stub stub(channel.get());
        //     stub.downloadVideo(ctnl, rpc_req, rpc_rsp, closure);
        //     DBG("downloadVideo success");
        // }
        // catch (const vp_error::VPException &e)
        // {
        //     brpc::ClosureGuard done_guard(done);
        //     ERR("downloadVideo exception : {}", e.what());
        //     api_message::DownloadVideoRsp rsp;
        //     rsp.set_errorcode(static_cast<int>(e.errCode()));
        //     rsp.set_errormsg(e.what());
        //     rsp.set_requestid(*rid);
        //     http_cntl->http_response().set_status_code(500);
        //     http_cntl->response_attachment().append(rsp.SerializeAsString());
        //     http_cntl->http_response().set_content_type("application/json");
        // }
        // 1. 提取会话ID（临时用户登录不需要），提取HTTP请求的URI，进行客户端请求鉴权
        
        brpc::Controller *http_cntl = (brpc::Controller *)controller;
        std::string uri = http_cntl->http_request().uri().path();
        const std::string *ssid = http_cntl->http_request().uri().GetQuery("sessionId");
        const std::string *rid = http_cntl->http_request().uri().GetQuery("requestId");
        try
        {
            // if (!ssid) {
            //     throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            // }
            // _svc_data->judgePermission(*ssid, uri);
            // 2. 提取请求中的图片文件ID（http请求的查询字符串中）
            const std::string *file_id = http_cntl->http_request().uri().GetQuery("fileId");
            if (!file_id)
            {
                throw vp_error::VPException(vp_error::VpError::CLIENT_REQUEST_PARAM_ERROR);
            }
            // 3. 组织rpc请求对象
            api_message::DownloadVideoReq *rpc_req = new api_message::DownloadVideoReq;
            api_message::DownloadVideoRsp *rpc_rsp = new api_message::DownloadVideoRsp;
            if (rid)
                rpc_req->set_requestid(*rid);
            if (ssid)
                rpc_req->set_sessionid(*ssid);
            if (file_id)
                rpc_req->set_fileid(*file_id);
            // 4. 获取子服务信道，向子服务转发请求（异步处理过程，需要先提前编写并设定响应回调函数--内部就是将响应转发给客户端即可）
            biterpc::ChannelPtr channel = _channels->getNode(_file_svc_name);
            if (!channel)
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            brpc::Controller *cntl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> cntl_guard(cntl);
                std::unique_ptr<api_message::DownloadVideoReq> req_guard(rpc_req);
                std::unique_ptr<api_message::DownloadVideoRsp> rsp_guard(rpc_rsp);
                if (cntl->Failed() || rpc_rsp->errorcode() != (int)vp_error::VpError::SUCCESS) {
                    //将rpc响应，转换成为http响应，发送给客户端
                    ERR("下载视频请求失败!");
                    http_cntl->http_response().set_status_code(500);
                    return ;
                }
                http_cntl->http_response().set_status_code(200);
                http_cntl->http_response().set_content_type(rpc_rsp->result().filemime());
                http_cntl->response_attachment().append(rpc_rsp->result().filedata()); });
            api_message::FileService_Stub stub(channel.get());
            stub.downloadVideo(cntl, rpc_req, rpc_rsp, closure);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("下载视频失败: {}!", e.what());
            brpc::ClosureGuard done_guard(done);
            http_cntl->http_response().set_status_code(500);
        }
    }
    void HttpServiceImpl::newVideo(::google::protobuf::RpcController *controller,
                                   const ::api_message::NewVideoReq *request,
                                   ::api_message::NewVideoRsp *response,
                                   ::google::protobuf::Closure *done)
    {
        DBG("recive a newVideo request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("newVideo RPC call failed! request_id={}, service_name={}, error={}, timeout_ms={}",
        request->requestid(),  // 请求ID，方便关联客户端
        _video_svc_name,        // 目标服务名，确认是否正确
        ctnl->ErrorText(),     // brpc 详细错误描述（核心！）
        ctnl->timeout_ms());   // 超时时间，判断是否超时
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.newVideo(ctnl, request, response, closure);
            DBG("newVideo success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("newVideo exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::removeVideo(::google::protobuf::RpcController *controller,
                                      const ::api_message::RemoveVideoReq *request,
                                      ::api_message::RemoveVideoRsp *response,
                                      ::google::protobuf::Closure *done)
    {
        DBG("recive a removeVideo request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("removeVideo failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.removeVideo(ctnl, request, response, closure);
            DBG("removeVideo success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("removeVideo exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::judgeLike(::google::protobuf::RpcController *controller,
                                    const ::api_message::JudgeLikeReq *request,
                                    ::api_message::JudgeLikeRsp *response,
                                    ::google::protobuf::Closure *done)
    {
        DBG("recive a judgeLike request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("judgeLike failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.judgeLike(ctnl, request, response, closure);
            DBG("judgeLike success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("judgeLike exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::setLike(::google::protobuf::RpcController *controller,
                                  const ::api_message::SetLikeReq *request,
                                  ::api_message::SetLikeRsp *response,
                                  ::google::protobuf::Closure *done)
    {

        DBG("recive a setLike request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("setLike failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.setLike(ctnl, request, response, closure);
            DBG("setLike success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("setLike exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::setPlay(::google::protobuf::RpcController *controller,
                                  const ::api_message::PlayVideoReq *request,
                                  ::api_message::PlayVideoRsp *response,
                                  ::google::protobuf::Closure *done)
    {
        DBG("recive a setPlay request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("setLike failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.setPlay(ctnl, request, response, closure);
            DBG("setPlay success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("setPlay exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::newBarrage(::google::protobuf::RpcController *controller,
                                     const ::api_message::NewBarrageReq *request,
                                     ::api_message::NewBarrageRsp *response,
                                     ::google::protobuf::Closure *done)
    {
        DBG("recive a newBarrage request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("setLike failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.newBarrage(ctnl, request, response, closure);
            DBG("newBarrage success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("newBarrage exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::getBarrage(::google::protobuf::RpcController *controller,
                                     const ::api_message::GetBarrageListReq *request,
                                     ::api_message::GetBarrageListRsp *response,
                                     ::google::protobuf::Closure *done)
    {
        DBG("recive a getBarrage request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("getBarrage failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.getBarrage(ctnl, request, response, closure);
            DBG("getBarrage success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("newBarrage exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::checkVideo(::google::protobuf::RpcController *controller,
                                     const ::api_message::CheckVideoReq *request,
                                     ::api_message::CheckVideoRsp *response,
                                     ::google::protobuf::Closure *done)
    {
        DBG("recive a checkVideo request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("checkVideo failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.checkVideo(ctnl, request, response, closure);
            DBG("checkVideo success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("checkVideo exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::saleVideo(::google::protobuf::RpcController *controller,
                                    const ::api_message::SaleVideoReq *request,
                                    ::api_message::SaleVideoRsp *response,
                                    ::google::protobuf::Closure *done)
    {
        DBG("recive a saleVideo request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("checkVideo failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.saleVideo(ctnl, request, response, closure);
            DBG("saleVideo success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("saleVideo exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::haltVideo(::google::protobuf::RpcController *controller,
                                    const ::api_message::HaltVideoReq *request,
                                    ::api_message::HaltVideoRsp *response,
                                    ::google::protobuf::Closure *done)
    {
        DBG("recive a haltVideo request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("haltVideo failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.haltVideo(ctnl, request, response, closure);
            DBG("haltVideo success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("haltVideo exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::userVideoList(::google::protobuf::RpcController *controller,
                                        const ::api_message::UserVideoListReq *request,
                                        ::api_message::UserVideoListRsp *response,
                                        ::google::protobuf::Closure *done)
    {
        DBG("recive a userVideoList request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("checkVideo failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.userVideoList(ctnl, request, response, closure);
            DBG("userVideoList success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("userVideoList exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::statusVideoList(::google::protobuf::RpcController *controller,
                                          const ::api_message::StatusVideoListReq *request,
                                          ::api_message::StatusVideoListRsp *response,
                                          ::google::protobuf::Closure *done)
    {
        DBG("recive a statusVideoList request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("statusVideoList failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.statusVideoList(ctnl, request, response, closure);
            DBG("statusVideoList success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("statusVideoList exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::allVideoList(::google::protobuf::RpcController *controller,
                                       const ::api_message::AllVideoListReq *request,
                                       ::api_message::AllVideoListRsp *response,
                                       ::google::protobuf::Closure *done)
    {
        DBG("recive a allVideoList request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("allVideoList failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.allVideoList(ctnl, request, response, closure);
            DBG("allVideoList success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("allVideoList exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::typeVideoList(::google::protobuf::RpcController *controller,
                                        const ::api_message::TypeVideoListReq *request,
                                        ::api_message::TypeVideoListRsp *response,
                                        ::google::protobuf::Closure *done)
    {
        DBG("recive a typeVideoList request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("typeVideoList failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.typeVideoList(ctnl, request, response, closure);
            DBG("typeVideoList success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("typeVideoList exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::tagVideoList(::google::protobuf::RpcController *controller,
                                       const ::api_message::TagVideoListReq *request,
                                       ::api_message::TagVideoListRsp *response,
                                       ::google::protobuf::Closure *done)
    {
        DBG("recive a tagVideoList request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("checkVideo failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.tagVideoList(ctnl, request, response, closure);
            DBG("tagVideoList success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("tagVideoList exception : {}", e.what());
            err_response(e.errCode());
        }
    }
    void HttpServiceImpl::keyVideoList(::google::protobuf::RpcController *controller,
                                       const ::api_message::KeyVideoListReq *request,
                                       ::api_message::KeyVideoListRsp *response,
                                       ::google::protobuf::Closure *done)
    {
        DBG("recive a keyVideoList request");
        auto err_response = [&](const vp_error::VpError &e)
        {
            response->set_errorcode(static_cast<int>(e));
            response->set_errormsg(vp_error::vp_error_to_string(e));
            response->set_requestid(request->requestid());
        };
        try
        {
            // 1. 提取会话id （临时用户不需要）
            auto ssid = request->sessionid();
            // 2. 提取http url （临时用户不需要）
            brpc::Controller *http_cntl = static_cast<brpc::Controller *>(controller);
            auto url = http_cntl->http_request().uri().path();

            // 3. 进行客户端请求
            _svc_data->judgePermission(ssid, url);
            // 4. 获取服务信道 箱子服务转发请求
            auto channel = _channels->getNode(_video_svc_name);
            if (!channel)
            {
                throw vp_error::VPException(vp_error::VpError::SERVICE_NOT_FOUND);
            }
            auto ctnl = new brpc::Controller;
            auto closure = biterpc::ClosureFactory::create([=]()
                                                           {
                brpc::ClosureGuard done_guard(done);
                std::unique_ptr<brpc::Controller> ctnl_guard(ctnl);
                if (ctnl->Failed()){
                    ERR("keyVideoList failed!");
                    err_response(vp_error::VpError::RPC_REQUEST_FAILED);
                } });

            api_message::VideoService_Stub stub(channel.get());
            stub.keyVideoList(ctnl, request, response, closure);
            DBG("keyVideoList success");
        }
        catch (const vp_error::VPException &e)
        {
            brpc::ClosureGuard done_guard(done);
            ERR("keyVideoList exception : {}", e.what());
            err_response(e.errCode());
        }
    }
}