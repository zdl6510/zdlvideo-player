#pragma once
#include <bite_scaffold/odb.h>
#include <bite_scaffold/redis.h>
#include <bite_scaffold/mq.h>

#include "data.h"
#include "data-odb.hxx"

namespace vp_data{
    class SessionData{
        public:
        SessionData(odb::database& db, sw::redis::Redis& redis, bitmq::Publisher& mq);

        private:
        odb::database& db;
        sw::redis::Redis& redis;
        bitmq::Publisher& mq;
    }
}


