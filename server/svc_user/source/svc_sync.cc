#include "svc_sync.h"
#include "video_count.h"
#include "video.h"

namespace svc_user
{

    CacheDelete::CacheDelete(const std::shared_ptr<sw::redis::Redis> &redis, const bitemq::MQClient::ptr &client,
                             const bitemq::declare_settings &mqsettings)
        : _redis(redis)
    {
        _publisher = std::make_shared<bitemq::Publisher>(client, mqsettings);
        _subscriber = std::make_shared<bitemq::Subscriber>(client, mqsettings);
        _subscriber->consume([this](const char *body, size_t len)
                             { this->callback(body, len); });
    }
    //  缓存同步接口，传入缓存 key发布时拿出消息
    void CacheDelete::sync(const std::string &key)
    {
        try
        {

            auto rtx = _redis->transaction(false, false);
            auto r = rtx.redis();
            api_message::DeleteCacheMsg msg;
            msg.add_key(key);
            bool ret = _publisher->publish(msg.SerializeAsString());
            if (!ret)
            {
                ERR("发布缓存删除延时消息失败");
                throw vp_error::VPException(vp_error::VpError::MQ_OP_FAILED);
            }
        }
        catch (const vp_error::VPException &e)
        {
            ERR("缓存同步接口异常：{}", e.what());
            throw;
        }
        catch (const std::exception &e)
        {
            ERR("服务器内部错误： {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }

    // 消息订阅回调函数，收到key之后会进行缓存数据删除
    void CacheDelete::callback(const char *body, size_t len)
    {
        // 1. 反序列化消息
        api_message::DeleteCacheMsg msg;
        bool ret = msg.ParseFromArray(body, len);
        if (!ret)
        {
            ERR("收到删除缓存延迟消息，但是反序列化失败！");
            return;
        }
        auto rtx = _redis->transaction(false, false);
        auto r = rtx.redis();
        int sz = msg.key_size();
        for (int i = 0; i < sz; i++)
        {
            std::string key = msg.key(i);
            r.del(key);
            DBG("收到删除缓存延迟消息，删除缓存key: {}", msg.key(i).c_str());
        }
    }

    
}