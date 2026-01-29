#pragma once

#include <bite_scaffold/odb.h>

#include <bite_scaffold/mq.h>
#include <bite_scaffold/log.h>
#include <bite_scaffold/redis.h>
#include "../common/error.h"
#include "data.h"
#include "data-odb.hxx"

namespace vp_data
{

    class UserCountData
    {
    public:
        using ptr = std::shared_ptr<UserCountData>;
        UserCountData(odb::transaction &mtx, const std::shared_ptr<sw::redis::Redis> &tran)
            :  _mysql(mtx.database()) ,_redis(tran) {}

        UserCount::ptr getCount(const std::string &uid);
        void updataPlayCount(const std::string &uid, int count);
        void updataLikeCount(const std::string &uid, int count);
        void updataFollowerCount(const std::string &uid, int count);
        void updataFollowedCount(const std::string &uid, int count);

    private:
        UserCount::ptr getCountFromDb(const std::string& uid);
        UserCount::ptr getCountFromCache(const std::string& uid);
        void insertToCache(const std::string& uid, const UserCount::ptr& uc);
        void updateCountToCache(const std::string& uid, 
        const std::string& ckey, int count);
        std::string getCacheKey(const std::string& uid);
    private:
        static const size_t _expire_time;
        static const std::string _prefix;

        // 需要进行数据在缓存级别的存储
        static const std::string _play_ckey;
        static const std::string _like_ckey;
        static const std::string _follower_ckey;
        static const std::string _followed_ckey;
        static const std::string _comment_ckey;
        static const std::string _collection_key;


        odb::database &_mysql;
        // 在这里直接传入rediskey的事务对象

        std::shared_ptr<sw::redis::Redis> _redis;
    };
}