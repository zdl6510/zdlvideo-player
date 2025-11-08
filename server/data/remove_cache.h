#pragma once

/*
    基于消息对队列进行封装，实现数据库到缓存的数据同步，双写删除策略
    封装思想：
     *1. 将消息订阅者和发布者封装到一起，创建交换机 & 队列进行绑定
     *2. 向外提供一个缓存的同步接口（传入一个·缓存  key，内部发布删除消息）
     *3. 内部实现一个消息订阅，订阅同步队列消息，收到消息后取出key，对缓存进行删除
*/

#include "data.h"
#include <bite_scaffold/mq.h>
#include <bite_scaffold/redis.h>
#include <bite_scaffold/log.h>

namespace vp_data
{

    class RemoveCache
    {

    public:
        using ptr = std::shared_ptr<RemoveCache>;
        /*
            1. 通过 mq_client对象，构造消息的发布者和订阅者对象，以及通过redis对象初始化redis操作对象
            2. 函数内部定义固定的交换机和队列，并进行绑定和消息订阅
        */
        RemoveCache(const bitemq::MQClient::ptr &client, const std::shared_ptr<sw::redis::Redis> &redis);
        //  缓存同步接口，传入缓存 key发布时拿出消息
        bool syncCache(const std::vector<std::string> &keys);

    private:
        // 消息订阅回调函数，收到key之后会进行缓存数据删除
        void callback(const char *body, size_t len);

    private:
        std::shared_ptr<sw::redis::Redis> _redis;
        bitemq::Publisher::ptr _publisher;
        bitemq::Subscriber::ptr _subscriber;
    };

    class RemoveCacheFactory
    {
    public:
        using ptr = std::shared_ptr<RemoveCacheFactory>;
        template <typename... Args>
        static RemoveCache::ptr create(Args &&...args)
        {
            return std::make_shared<RemoveCache>(std::forward<Args>(args)...);
        }
    };
}