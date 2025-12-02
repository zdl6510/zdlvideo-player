#pragma once 
#include <google/protobuf/message.h>
#include <bite_scaffold/mq.h>

namespace vp_data{
    class CacheSync{
        public:
        using ptr = std::shared_ptr<CacheSync>;
        CacheSync(const bitemq::MQClient::ptr& mq_client,
        const bitemq::declare_settings& settings,
        bitemq::MessageCallback&& callback);
        void sync(google::protobuf::Message& message);
        private:
        // 三个私有成员对象
        bitemq::declare_settings _settings;
        bitemq::MessageCallback _callback;
        bitemq::Publisher::ptr _publisher;
        bitemq::Subscriber::ptr _subscriber;
    };
}