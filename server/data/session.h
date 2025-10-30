#pragma once
#include <bite_scaffold/odb.h>
#include <bite_scaffold/redis.h>
#include <bite_scaffold/mq.h>

#include <data.h>
#include <data-odb.hxx>
#include "db2cache.h"
namespace vp_data{
    class SessionData{
        public:
        SessionData(odb::database& db, sw::redis::Redis& redis, DB2Cache::ptr& sync);

        // 1. 新增数据库会话
        void insert(Session& session);
        // 2. 更新数据库会话，并删除会话缓存，发布删除消息
        void update(Session& session);
        // 3. 通过会话 id删除数据库， 删除会话缓存，发布删除消息
        void removeBySid(const std::string& sid);
        // 4. 通过用户 id删除数据库， 删除会话缓存，发布删除消息
        void removeByUid(const std::string& uid);
        // 5. 通过会话 id获取会话(优先从缓存获取，缓存未命中，从数据库获取)
        Session::ptr selectBySid(const std::string& sid);


        private:
        // 定义私有结构
        // * 1. 向数据库添加会话信息
        void insertToDb(Session& session);
        // * 2. 从数据库获取会话id
        Session::ptr selectFromDb(const std::string& sid);
        // * 3. 修改数据库会话信息
        void updateToDb(Session& session);
        // *4. 通过会话id删除数据库会话
        void removeBySidFromDb(const std::string& sid);
        // *5. 通过用户id删除数据库会话
        void removeByUidFromDb(const std::string& uid);
        // *6. 向redis添加会话缓存
        void insertToRedis(Seesion& session);
        // *7. 从redis获取会话缓存
        Session::ptr selectFromRedis(const std::string& sid);
        // *8. 从redis删除会话缓存
        void removeFromRedis(const std::string& sid);
        // *9. 发布会话删除消息
        // void publishDeleteMsg(const std::string& sid);
        // *10.通过会话id获取缓存key
        std::string getCacheKey(const std::string& sid);

        private:
        static const std::string _cache_prefix = "vp_session_";
        static const std::string _cache_expire = 3600;
        static const std::string _field_session_id = "sessionId";;
        static const std::string _field_user_id = "userId";
        odb::database& _db;
        sw::redis::Redis& _redis;
         DB2Cache::ptr& sync;
    }
}


