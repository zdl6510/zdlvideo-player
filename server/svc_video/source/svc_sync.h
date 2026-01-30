#pragma once
#include <sync.h>
#include <bite_scaffold/mq.h>
#include <bite_scaffold/redis.h>
#include <bite_scaffold/log.h>
#include <message.pb.h>
#include <bite_scaffold/odb.h>

namespace svc_video{
    class CacheDelete : public vp_sync::CacheSync{

        public:
        using ptr = std::shared_ptr<CacheDelete>;
        /*
            1. 通过 mq_client对象，构造消息的发布者和订阅者对象，以及通过redis对象初始化redis操作对象
            2. 函数内部定义固定的交换机和队列，并进行绑定和消息订阅
        */
        CacheDelete(const std::shared_ptr<sw::redis::Redis> &redis, const bitemq::MQClient::ptr &client, 
        const bitemq::declare_settings& mqsettings);
        //  缓存同步接口，传入缓存 key发布时拿出消息
        virtual void sync(const std::string &keys) override;

    private:
        // 消息订阅回调函数，收到key之后会进行缓存数据删除
        void callback(const char *body, size_t len);

    private:
        std::shared_ptr<sw::redis::Redis> _redis;
        bitemq::Publisher::ptr _publisher;
        bitemq::Subscriber::ptr _subscriber;
    };

    class CacheToDB : public vp_sync::CacheSync{
        public:
        CacheToDB(const std::shared_ptr<odb::database>& mysql,
        const std::shared_ptr<sw::redis::Redis> &redis,
        const CacheDelete::ptr& delete_cache,
        const bitemq::MQClient::ptr &client,
        const bitemq::declare_settings& mqsettings
        );
        virtual void sync(const std::string &keys) override;
        private:
        void callback(const char *body, size_t len);
        std::shared_ptr<sw::redis::Redis> _redis;
        std::shared_ptr<odb::database> _mysql;
        CacheDelete::ptr _delete_cache;
        bitemq::Publisher::ptr _publisher;
        bitemq::Subscriber::ptr _subscriber;
    };
}