#include "cache_sync.h"

namespace vp_data
{
    CacheSync::CacheSync(const bitemq::MQClient::ptr &mq_client,
                         const bitemq::declare_settings &settings,
                         bitemq::MessageCallback &&callback):
                         _settings(settings), _callback(std::move(callback))
    {
        _publisher = std::make_shared<bitemq::Publisher>(mq_client, settings);
        _subscriber = std::make_shared<bitemq::Subscriber>(mq_client, settings);
        _subscriber->consume(std::forward<bitemq::MessageCallback>(_callback));

    }
    void CacheSync::sync(google::protobuf::Message &message)
    {
        _publisher->publish(message.SerializeAsString());
    }
}