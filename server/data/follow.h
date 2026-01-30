#pragma once

#include "remove_cache.h"
#include <bite_scaffold/odb.h>

#include <bite_scaffold/mq.h>
#include <bite_scaffold/log.h>
#include <bite_scaffold/redis.h>
#include "../common/error.h"
#include "data.h"
#include "data-odb.hxx"
#include "remove_cache.h"



namespace vp_data{
    class FollowData {
        public:
        using ptr = std::shared_ptr<FollowData>;
        FollowData(odb::transaction& mtx) : _mysql(mtx.database()) {}
        void insert(const std::string& follower_uid, 
        const std::string& followed_uid);
        void insert(vp_data::Follow follow);
        void remove(const std::string& follower_uid, 
        const std::string& followed_uid);
        bool is_followed(const std::string& follower_uid, 
        const std::string& followed_uid);
        private:
        // 关于关注表的使用就只涉及到了数据库的操作
        odb::database& _mysql;
    };
}