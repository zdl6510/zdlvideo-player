#pragma once
#include <bite_scaffold/rpc.h>
#include "svc_rpc.h"
#include "svc_data.h"
#include <bite_scaffold/etcd.h>

namespace svc_gateway
{

    class GateWayServer
    {
    public:
        using ptr = std::shared_ptr<GateWayServer>;
        GateWayServer(const std::shared_ptr<brpc::Server> &server) :_server(server) {}
        void start(){ _server->RunUntilAskedToQuit();}
    private:
        // 在gateway服务器中不粗要保留其他多余的对象，只需要保留可以发现服务器的etcd对象
        std::shared_ptr<brpc::Server> _server;
    };
    // 发现注册服务器注册配置信息
    struct discovery_settings{
        std::string registry_center_addr;
        std::string user_svc_name;
        std::string file_svc_name;
        std::string video_svc_name;

    };

    class GateWayServerBuilder
    {
    public:
        GateWayServerBuilder() = default;
        ~GateWayServerBuilder() = default;
        GateWayServerBuilder& withListenPort(unsigned int listen_port);
        GateWayServerBuilder& withDiscoverySettings(const discovery_settings& settings);
        GateWayServerBuilder& withMysqlSettings(const biteodb::mysql_settings& mysql_settings);
        GateWayServerBuilder& withRedisSettings(const biteredis::redis_settings& redis_settings);
        GateWayServer::ptr build();
    private:
        unsigned int _listen_port;
        discovery_settings _discovery_settings;
        biteodb::mysql_settings _mysql_settings;
        biteredis::redis_settings _redis_settings;

    };
}