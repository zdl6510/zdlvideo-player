#include "remove_cache.h"
#include <message.pb.h>

namespace vp_data
{
    /*
            1. 通过 mq_client对象，构造消息的发布者和订阅者对象，以及通过redis对象初始化redis操作对象
            2. 函数内部定义固定的交换机和队列，并进行绑定和消息订阅
        */
    RemoveCache::RemoveCache(const bitemq::MQClient::ptr &client,
                             const std::shared_ptr<sw::redis::Redis> &redis)
        : _redis(redis)
    {
        bitemq::declare_settings settings{
            .exchange = "delete_cache_exchange",
            .exchange_type = "delayed", // 要是用延时队列
            .queue = "delete_cache_queue",
            .binding_key = "delete_cache_key",
            .delayed_ttl = 3000};
        _publisher = std::make_shared<bitemq::Publisher>(client, settings);
        _subscriber = std::make_shared<bitemq::Subscriber>(client, settings);
        _subscriber->consume(std::bind(&RemoveCache::callback, this, std::placeholders::_1, std::placeholders::_2));
    }
    //  缓存同步接口，传入缓存 key发布时拿出消息
    bool RemoveCache::syncCache(const std::vector<std::string> &keys)
    {
        if (keys.empty())
            return true;
        api_message::DeleteCacheMsg msg;
        auto rtx = _redis->transaction(0, 0);
        auto r = rtx.redis();
        for (auto &key : keys)
        {
            r.del(key);
            msg.add_key(key);
        }
        _publisher->publish(msg.SerializeAsString());
        return true;
    }
    // 消息订阅回调函数，收到key之后会进行缓存数据删除
    void RemoveCache::callback(const char *body, size_t len)
    {
        api_message::DeleteCacheMsg msg;
        bool ret = msg.ParseFromArray(body, len);
        if (!ret)
        {
            ERR("收到缓存同步消息，但是消息反序列化失败！");
            return;
        }

        auto rtx = _redis->transaction(0, 0);
        auto r = rtx.redis();
        int sz = msg.key_size();
        for (int i = 0; i < sz; i++)
        {
            r.del(msg.key(i));
            DBG("收到缓存同步消息，删除缓存key：{}", msg.key(i).c_str());
        }
    }
}