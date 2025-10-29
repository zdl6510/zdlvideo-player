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
#include <sw/redis++/redis++.h>

namespace vp_data{

    class DB2Cache{

        public:

        DB2Cache(bitmq::MQClient::ptr& client, std::shared_ptr<sw::redis::Redis>& redis);
        private:
        std::shared_ptr<sw::redis::Redis> _redis;
        bitemq::Publisher _publisher;
        bitemq::Subscriber _subscriber;

    };

}