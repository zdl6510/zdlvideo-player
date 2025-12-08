#include "svc_server.h"

namespace svc_gateway
{
    GateWayServerBuilder &GateWayServerBuilder::withListenPort(unsigned int listen_port)
    {
        _listen_port = listen_port;
        return *this;
    }
    GateWayServerBuilder &GateWayServerBuilder::withDiscoverySettings(const discovery_settings &settings)
    {
        _discovery_settings = settings;
        return *this;
    }
    GateWayServerBuilder &GateWayServerBuilder::withMysqlSettings(const biteodb::mysql_settings &mysql_settings)
    {
        _mysql_settings = mysql_settings;
        return *this;
    }
    GateWayServerBuilder &GateWayServerBuilder::withRedisSettings(const biteredis::redis_settings &redis_settings)
    {
        _redis_settings = redis_settings;
        return *this;
    }

    GateWayServer::ptr GateWayServerBuilder::build()
    {

        // 构造数据库和缓存操作对象 同时构造数据业务对象
        auto mysql = biteodb::DBFactory::mysql(_mysql_settings);
        auto redis = biteredis::RedisFactory::create(_redis_settings);
        auto svc_data = std::make_shared<SvcData>(redis, mysql);
        // 构造信道管理对象
        auto channels = std::make_shared<biterpc::SvcChannels>();
        channels->setWatch(_discovery_settings.user_svc_name);
        channels->setWatch(_discovery_settings.file_svc_name);
        channels->setWatch(_discovery_settings.video_svc_name);
        auto online_cb = [&](const std::string &svc_name, const std::string &addr)
        {
            channels->addNode(svc_name, addr);
        };
        auto offline_cb = [&](const std::string &svc_name, const std::string &addr)
        {
            channels->delNode(svc_name, addr);
        };
        // 构造服务发现对象

        auto watcher = std::make_shared<bitesvc::SvcWatcher>(_discovery_settings.registry_center_addr, online_cb, offline_cb);
        watcher->watch();

        auto http_service_impl = new HttpServiceImpl(
            channels, watcher, svc_data,  _discovery_settings.user_svc_name, _discovery_settings.file_svc_name,
            _discovery_settings.video_svc_name);

        auto server = std::make_shared<brpc::Server>();
        int ret = server->AddService(http_service_impl, brpc::SERVER_OWNS_SERVICE);
        if (ret == -1){
            ERR("add the service to server failed");
            std::abort();
        }
        brpc::ServerOptions options;
        options.idle_timeout_sec = 10;
        ret = server->Start(_listen_port, &options);
        if (ret == -1){
            ERR("start the server failed, port: {}", _listen_port);
            std::abort();
        }


        // 构造网关服务器对象
        auto gateway_server = std::make_shared<GateWayServer>(server);
        return gateway_server;
    }

}