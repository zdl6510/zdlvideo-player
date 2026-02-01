#pragma once
#include <bite_scaffold/odb.h>

#include <bite_scaffold/mq.h>
#include <bite_scaffold/log.h>
#include <bite_scaffold/redis.h>
#include "../common/error.h"
#include "../common/sync.h"
#include "data.h"
#include "data-odb.hxx"

namespace vp_data
{
    class SessionData
    {
    public:
        using ptr = std::shared_ptr<SessionData>;
        SessionData(odb::transaction &mtx, const std::shared_ptr<sw::redis::Redis> &rtx, const vp_sync::CacheSync::ptr &sync);
        SessionData(odb::transaction &mtx, const std::shared_ptr<sw::redis::Redis> &rtx):
        _db(mtx.database()), _redis(rtx), _sync(nullptr) {}
        // 1. 新增数据库会话    
        void insert(Session &session);
        // 2. 更新数据库会话，并删除会话缓存，发布删除消息
        void update(Session &session);
        // 3. 通过会话 id删除数据库， 删除会话缓存，发布删除消息
        void removeBySid(const std::string &sid);
        // 4. 通过用户 id删除数据库， 删除会话缓存，发布删除消息
        void removeByUid(const std::string &uid);
        // 5. 通过会话 id获取会话(优先从缓存获取，缓存未命中，从数据库获取)
        Session::ptr selectBySid(const std::string &sid);

    private:
        // 定义私有结构
        // * 0. 通过用户 id 来获取该用户所有的会话 id（一个我用户可能存在多个会话id）;
        std::vector<Session::ptr> selectFromDbByUid(const std::string &uid);
        // * 1. 向数据库添加会话信息
        void insertToDb(Session &session);
        // * 2. 从数据库获取会话id
        Session::ptr selectFromDb(const std::string &sid);
        // * 3. 修改数据库会话信息
        void updateToDb(Session &session);
        // *4. 通过会话id删除数据库会话
        void removeBySidFromDb(const std::string &sid);
        // *5. 通过用户id删除数据库会话
        void removeByUidFromDb(const std::string &uid);
        // *6. 向redis添加会话缓存
        void insertToRedis(Session &session);
        // *7. 从redis获取会话缓存
        Session::ptr selectFromRedis(const std::string &sid);
        // *8. 从redis删除会话缓存
        void removeFromRedis(const std::string &sid);
        // *9. 发布会话删除消息
        // void publishDeleteMsg(const std::string& sid);
        // *10.通过会话id获取缓存key
        std::string getCacheKey(const std::string &sid);

    private:
        static const std::string _cache_prefix;
        static const size_t _cache_expire;
        static const std::string _field_session_id;
        static const std::string _field_user_id;
        odb::database &_db;
        std::shared_ptr<sw::redis::Redis> _redis;
        vp_sync::CacheSync::ptr _sync;
    };
}
