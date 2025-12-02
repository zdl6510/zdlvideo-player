#include "svc_server.h"

namespace svc_video
{

    VideoServer::VideoServer(const std::shared_ptr<brpc::Server> &server,
                             const bitesvc::SvcProvider::ptr &registry) : _server(server),
                                                                          _registry(registry)
    {
    }
    void VideoServer::start()
    {
        _server->RunUntilAskedToQuit();
    }

    VideoServerBuilder &VideoServerBuilder::withListenPort(unsigned int listen_port)
    {
        _listen_port = listen_port;
        return *this;
    }
    VideoServerBuilder &VideoServerBuilder::withMqUrl(const std::string &mq_url)
    {
        _mq_url = mq_url;
        return *this;
    }
    VideoServerBuilder &VideoServerBuilder::withRegistrySettings(const registry_settings &reg_settings)
    {
        _reg_settings = reg_settings;
        return *this;
    }
    VideoServerBuilder &VideoServerBuilder::withMysqlSettings(const biteodb::mysql_settings &mysql_settings)
    {
        _mysql_settings = mysql_settings;
        return *this;
    }
    VideoServerBuilder &VideoServerBuilder::withRedisSettings(const biteredis::redis_settings &redis_settings)
    {
        _redis_settings = redis_settings;
        return *this;
    }
    VideoServerBuilder &VideoServerBuilder::withMqDelCacheSettings(const std::string &declare_settings)
    {
        auto delete_queue_info = biteutil::JSON::unserialize(declare_settings);
        if (!delete_queue_info)
        {
            ERR("delete_queue_info 反序列化失败");
            std::abort();
        }

        _del_cache_settings = {
            .exchange = (*delete_queue_info)["exchange"].asString(),
            .exchange_type = (*delete_queue_info)["type"].asString(),
            .queue = (*delete_queue_info)["queue"].asString(),
            .binding_key = (*delete_queue_info)["binding_key"].asString(),
            .delayed_ttl = static_cast<size_t>((*delete_queue_info)["delayed_ttl"].asInt64() * 1000)};
        return *this;
    }
    VideoServerBuilder &VideoServerBuilder::withMqSyncCacheSettings(const std::string &declare_settings)
    {
        auto delete_queue_info = biteutil::JSON::unserialize(declare_settings);
        if (!delete_queue_info)
        {
            ERR("delete_queue_info 反序列化失败");
            std::abort();
        }

        _sync_cache_settings = {
            .exchange = (*delete_queue_info)["exchange"].asString(),
            .exchange_type = (*delete_queue_info)["type"].asString(),
            .queue = (*delete_queue_info)["queue"].asString(),
            .binding_key = (*delete_queue_info)["binding_key"].asString(),
            .delayed_ttl = static_cast<size_t>((*delete_queue_info)["delayed_ttl"].asInt64() * 1000)};
        return *this;
    }
    VideoServerBuilder &VideoServerBuilder::withMqDelFileSettings(const std::string &declare_settings)
    {
        auto delete_queue_info = biteutil::JSON::unserialize(declare_settings);
        if (!delete_queue_info)
        {
            ERR("delete_queue_info 反序列化失败");
            std::abort();
        }

        _del_files_settings = {
            .exchange = (*delete_queue_info)["exchange"].asString(),
            .exchange_type = (*delete_queue_info)["type"].asString(),
            .queue = (*delete_queue_info)["queue"].asString(),
            .binding_key = (*delete_queue_info)["binding_key"].asString(),
        };
        return *this;
    }
    VideoServerBuilder &VideoServerBuilder::withMqTranscodeSettings(const std::string &declare_settings)
    {
        auto delete_queue_info = biteutil::JSON::unserialize(declare_settings);
        if (!delete_queue_info)
        {
            ERR("delete_queue_info 反序列化失败");
            std::abort();
        }

        _transcode_settings = {
            .exchange = (*delete_queue_info)["exchange"].asString(),
            .exchange_type = (*delete_queue_info)["type"].asString(),
            .queue = (*delete_queue_info)["queue"].asString(),
            .binding_key = (*delete_queue_info)["binding_key"].asString(),
        };
        return *this;
    }
    VideoServerBuilder &VideoServerBuilder::withElasticSettings(const std::string &declare_settings)
    {
        _es_url = declare_settings;
        return *this;
    }
    VideoServer::ptr VideoServerBuilder::build()
    {
        auto mq_client = bitemq::MQFactory::create<bitemq::MQClient>(_mq_url);
        auto del_file_publisher = bitemq::MQFactory::create<bitemq::Publisher>(mq_client, _del_files_settings);
        auto sync_cache_publisher = bitemq::MQFactory::create<bitemq::Publisher>(mq_client, _sync_cache_settings);
        auto del_cache_publisher = bitemq::MQFactory::create<bitemq::Publisher>(mq_client, _del_cache_settings);
        auto transcode_publisher = bitemq::MQFactory::create<bitemq::Publisher>(mq_client, _transcode_settings);

        // SvcData(const std::shared_ptr<sw::redis::Redis> &_redis,
        std::shared_ptr<sw::redis::Redis> redis = biteredis::RedisFactory::create(_redis_settings);
        // const std::shared_ptr<odb::database> &_mysql,
        auto mysql = biteodb::DBFactory::mysql(_mysql_settings);
        // const vp_data::CacheSync::ptr &_cache_to_db_sync,
        auto del_cb = std::bind(&svc_video::SvcData::deleteSync, redis, std::placeholders::_1, std::placeholders::_2);
        // const vp_data::CacheSync::ptr &_cache_delete_sync,
        auto cache_delete_sync = std::make_shared<vp_data::CacheSync>(mq_client, _del_cache_settings, del_cb);

        auto sync_cb = std::bind(&svc_video::SvcData::cacheToDBSync, mysql, redis, cache_delete_sync, std::placeholders::_1, std::placeholders::_2);
        auto cache_to_db_sync = std::make_shared<vp_data::CacheSync>(mq_client, _sync_cache_settings, sync_cb);
        // const vp_data::RemoveCache::ptr &del_sync,
        auto del_sync = std::make_shared<vp_data::RemoveCache>(mq_client, redis);
        // const biteics::ESClient::ptr &_es_client,
        std::vector es{{_es_url}};
        auto es_client = std::make_shared<biteics::ESClient>(es);
        // const bitemq::Publisher::ptr &_del_file_publisher,

        // const bitemq::Publisher::ptr &_transcode_publisher);

        auto svc_data = std::make_shared<svc_video::SvcData>(redis, mysql, cache_to_db_sync,
                                                             cache_delete_sync, del_sync, es_client,
                                                             del_file_publisher, transcode_publisher);

        auto *video_service = new VideoServiceImpl(svc_data);
        auto server = std::make_shared<brpc::Server>();
        int ret = server->AddService(video_service, brpc::SERVER_OWNS_SERVICE);
        if (ret == -1)
        {
            ERR("添加videoService服务失败！");
            std::abort();
        }
        brpc::ServerOptions options;
        options.idle_timeout_sec = -1;
        ret = server->Start(_listen_port, &options);
        if (ret == -1)
        {
            ERR("启动brpc失败， 端口：%d", _listen_port);
            std::abort();
        }

        auto provider = std::make_shared<bitesvc::SvcProvider>(
            _reg_settings.registry_center_addr,
            _reg_settings.service_name, _reg_settings.service_addr);
        // 注册服务
        provider->registry();

        auto user_server = std::make_shared<VideoServer>(server, provider);
        return user_server;
    }

}