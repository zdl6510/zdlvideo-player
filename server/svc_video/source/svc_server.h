#pragma once
#include <bite_scaffold/rpc.h>
#include "svc_rpc.h"
#include "svc_data.h"
#include <bite_scaffold/etcd.h>

namespace svc_video
{
    struct registry_settings
    {
        std::string registry_center_addr; // 注册中心地址
        std::string service_name;         // 服务名称
        std::string service_addr;         // 服务地址
    };
    class VideoServer
    {
    public:
        using ptr = std::shared_ptr<VideoServer>;
            VideoServer(const std::shared_ptr<brpc::Server> &server,
                    const bitesvc::SvcProvider::ptr &registry);
            void start();

    private:
        std::shared_ptr<brpc::Server> _server; // 用于搭建网络服务器
        bitesvc::SvcProvider::ptr _registry;   // 用于搭建注册服务中心
    };

    class VideoServerBuilder
    {
    public:
        VideoServerBuilder() = default;
        ~VideoServerBuilder() = default;
        VideoServerBuilder &withListenPort(unsigned int listen_port);
        VideoServerBuilder &withMqUrl(const std::string &mq_url);
        VideoServerBuilder &withRegistrySettings(const registry_settings &reg_settings);
        VideoServerBuilder &withMysqlSettings(const biteodb::mysql_settings &mysql_settings);
        VideoServerBuilder &withRedisSettings(const biteredis::redis_settings &redis_settings);
        VideoServerBuilder &withMqDelCacheSettings(const std::string &declare_settings);
        VideoServerBuilder &withMqSyncCacheSettings(const std::string &declare_settings);
        VideoServerBuilder &withMqDelFileSettings(const std::string &declare_settings);
        VideoServerBuilder &withMqTranscodeSettings(const std::string &declare_settings);
        VideoServerBuilder &withElasticSettings(const std::string &declare_settings);
        VideoServer::ptr build();

    private:
        unsigned int _listen_port;
        std::string _mq_url;
        registry_settings _reg_settings;
        biteodb::mysql_settings _mysql_settings;
        biteredis::redis_settings _redis_settings;
        bitemq::declare_settings _del_cache_settings;
        bitemq::declare_settings _sync_cache_settings;
        bitemq::declare_settings _del_files_settings;
        bitemq::declare_settings _transcode_settings;
        std::string _es_url;
    };
}