#include "svc_server.h"
#include <bite_scaffold/log.h>
#include <bite_scaffold/util.h>
namespace svc_user
{

    UserServer::UserServer(const std::shared_ptr<brpc::Server> &server,
                           const bitesvc::SvcProvider::ptr &registry) : _server(server), _registry(registry)
    {
    }
    void UserServer::start()
    {
        _server->RunUntilAskedToQuit();
    }

    UserServerBuilder &UserServerBuilder::
        withListenPort(unsigned int listen_port)
    {

        _listen_port = listen_port;
        return *this;
    }
    UserServerBuilder &UserServerBuilder::
        withRegistrySettings(const registry_settings &reg_settings)
    {

        _reg_settings = reg_settings;
        return *this;
    }
    UserServerBuilder &UserServerBuilder::
        withMysqlSettings(const biteodb::mysql_settings &mysql_settings)
    {
        _mysql_settings = mysql_settings;
        return *this;
    }
    UserServerBuilder &UserServerBuilder::
        withRedisSettings(const biteredis::redis_settings &redis_settings)
    {

        _redis_settings = redis_settings;
        return *this;
    }
    UserServerBuilder &UserServerBuilder::
        withMqDeleteCacheSettings(const string &declare_settings)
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
            .delayed_ttl = static_cast<size_t>((*delete_queue_info)["delayed_ttl"].asInt64() * 1000)
        } ;
        return *this;
    }
    UserServerBuilder &UserServerBuilder::
        withMqDeleteFileSettings(const string &declare_settings)
    {
        auto delete_queue_info = biteutil::JSON::unserialize(declare_settings);
        if (!delete_queue_info)
        {
            ERR("delete_queue_info 反序列化失败");
            std::abort();
        }

        _del_file_settings = {
            .exchange = (*delete_queue_info)["exchange"].asString(),
            .exchange_type = (*delete_queue_info)["type"].asString(),
            .queue = (*delete_queue_info)["queue"].asString(),
            .binding_key = (*delete_queue_info)["binding_key"].asString(),
        } ;
        return *this;
    }
    UserServerBuilder &UserServerBuilder::
        withMailSettings(const bitecode::mail_settings &mail_settings)
    {
        _mail_settings = mail_settings;
        return *this;
    }
    UserServerBuilder &UserServerBuilder::
        withMqUrl(const std::string &mq_url)
    {
        _mq_url = mq_url;
        return *this;
    }
    UserServer::ptr UserServerBuilder::build()
    {
        auto mq_client = bitemq::MQFactory::create<bitemq::MQClient>(_mq_url);
        auto del_file_publisher = bitemq::MQFactory::create<bitemq::Publisher>(
            mq_client, _del_file_settings);
        

        auto redis = biteredis::RedisFactory::create(_redis_settings);
        auto mysql = biteodb::DBFactory::mysql(_mysql_settings);
        auto delete_cache = std::make_shared<svc_user::CacheDelete>(redis, mq_client, _del_cache_settings);

        auto svc_data = std::make_shared<SvcData>(redis, mysql, delete_cache);
        auto mail_client = std::make_shared<bitecode::MailClient>(_mail_settings);
        auto provider = std::make_shared<bitesvc::SvcProvider>(
            _reg_settings.registry_center_addr,
            _reg_settings.service_name, _reg_settings.service_addr);
        auto user_service_impl = new UserServiceImpl(svc_data, del_file_publisher, mail_client);

        auto server = std::make_shared<brpc::Server>();
        int ret = server->AddService(user_service_impl, brpc::SERVER_OWNS_SERVICE);
        if (ret == -1)
        {
            ERR("添加服务失败！");
            std::abort();
        }
        brpc::ServerOptions options;
        options.idle_timeout_sec = -1;
        ret = server->Start(_listen_port, &options);
        if (ret == -1)
        {
            ERR("启动brpc失败， 端口：{}", _listen_port);
            std::abort();
        }
        // 注册服务
        provider->registry();

        auto user_server = std::make_shared<UserServer>(server, provider);
        return user_server;
    }
}