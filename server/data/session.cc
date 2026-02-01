#include "session.h"

namespace vp_data
{

    const std::string SessionData::_cache_prefix = "vp_session_";
    const size_t SessionData::_cache_expire = 3600;
    const std::string SessionData::_field_session_id = "sessionId";
    ;
    const std::string SessionData::_field_user_id = "userId";

    SessionData::SessionData(odb::transaction &mtx, const std::shared_ptr<sw::redis::Redis> &rtx, const vp_sync::CacheSync::ptr &sync)
        : _db(mtx.database()), _redis(rtx), _sync(sync)
    {
    }

    // 1. 新增数据库会话
    void SessionData::insert(Session &session)
    {
        try
        {
            insertToDb(session);
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
    }
    // 2. 更新数据库会话，并删除会话缓存，发布删除消息
    void SessionData::update(Session &session)
    {

        try
        {
            auto ss = this->selectFromDb(session.session_id());
            if (!ss)
            {
                insertToDb(session);
                return;
            }
            // ss->set_user_id(*session.user_id()); // 但是你这里解引用了
            ss->set_user_id(session.user_id()); // 但是你这里解引用了
            updateToDb(*ss);
            _sync->sync(this->getCacheKey(session.session_id()));
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
    }
    // 3. 通过会话 id删除数据库， 删除会话缓存，发布删除消息
    void SessionData::removeBySid(const std::string &sid)
    {
        try
        {
            removeBySidFromDb(sid);
            _sync->sync(this->getCacheKey(sid));
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
    }
    // 4. 通过用户 id删除数据库， 删除会话缓存，发布删除消息
    void SessionData::removeByUid(const std::string &uid)
    {

        try
        {
            // 1. 通过用户id获取会话id
            auto list = selectFromDbByUid(uid);
            if (list.empty())
                return;
            // 2. 删除所有会话缓存
            // 4. 删除数据库会话
            removeByUidFromDb(uid);
            for (auto &session : list)
            {
                DBG("删除用户{}, 原有的会话: {}", *session->user_id(), session->session_id());
                _sync->sync(this->getCacheKey(session->session_id()));
            }
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
    }
    // 5. 通过会话 id获取会话(优先从缓存获取，缓存未命中，从数据库获取)
    Session::ptr SessionData::selectBySid(const std::string &sid)
    {
        try
        {
            Session::ptr session = selectFromRedis(sid);
            if (session)
                return session;
            session = selectFromDb(sid);
            if (session)
                insertToRedis(*session);
            return session;
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
    }

    // * 0. 通过用户 id 来获取该用户所有的会话 id（一个我用户可能存在多个会话id）;
    std::vector<Session::ptr> SessionData::selectFromDbByUid(const std::string &uid)
    {
        try
        {
            using Query = odb::query<SessionPtr>;
            using Result = odb::result<SessionPtr>;
            Result res = _db.query<SessionPtr>(Query::user_id == uid);
            std::vector<Session::ptr> sessions;
            for (auto &r : res)
            {
                sessions.push_back(r.session);
            }
            return sessions;
        }
        catch (const odb::exception &e)
        {
            ERR("查询用户{}的会话失败: {}", uid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }

    // * 1. 向数据库添加会话信息
    void SessionData::insertToDb(Session &session)
    {
        try
        {
            _db.persist(session);
        }
        catch (const odb::exception &e)
        {
            ERR("向数据库添加会话失败: {}", session.session_id());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // * 2. 从数据库获取会话id
    Session::ptr SessionData::selectFromDb(const std::string &sid)
    {
        try
        {
            using Query = odb::query<Session>;
            Session::ptr res(_db.query_one<Session>(Query::session_id == sid));
            return res;
        }
        catch (const odb::exception &e)
        {
            ERR("从数据库获取会话失败: {}", sid);
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // * 3. 修改数据库会话信息
    void SessionData::updateToDb(Session &session)
    {
        try
        {
            if (session.session_id().empty())
            {
                std::cout << "session为空" << std::endl;
            }
            else
            {
                std::cout << "session_id: " << session.session_id() << std::endl;
            }
            _db.update(session);
        }
        catch (const odb::exception &e)
        {
            ERR("修改数据库会话信息失败: {}", session.session_id());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // *4. 通过会话id删除数据库会话
    void SessionData::removeBySidFromDb(const std::string &sid)
    {
        try
        {
            using Query = odb::query<Session>;
            _db.erase_query<Session>(Query::session_id == sid);
        }
        catch (const odb::exception &e)
        {
            ERR("通过会话id删除数据库会话失败: {}", sid);
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // *5. 通过用户id删除数据库会话
    void SessionData::removeByUidFromDb(const std::string &uid)
    {
        try
        {
            using Query = odb::query<Session>;
            _db.erase_query<Session>(Query::user_id == uid);
        }
        catch (const odb::exception &e)
        {
            ERR("通过用户id删除数据库会话失败: {}", uid);
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // *6. 向redis添加会话缓存
    void SessionData::insertToRedis(Session &session)
    {
        try
        {
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            std::string key = getCacheKey(session.session_id());
            std::unordered_map<std::string, std::string> data;
            data[_field_session_id] = session.session_id();
            if (session.user_id())
            {
                data[_field_user_id] = *session.user_id();
            }

            redis.hmset(key, data.begin(), data.end());
            redis.expire(key, std::chrono::seconds(_cache_expire));
        }
        catch (const std::exception &e)
        {
            ERR("向缓存中添加会话失败: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }

    // *7. 从redis获取会话缓存
    Session::ptr SessionData::selectFromRedis(const std::string &sid)
    {

        try
        {
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            // * 1. 构造缓存 key
            std::string key = getCacheKey(sid);
            // * 2. 通过key来获取缓存
            std::unordered_map<std::string, std::string> results;
            redis.hgetall(key, std::inserter(results, results.end()));
            if (results.size() == 0)
                return nullptr;
            // *3. 构造 session对象
            Session::ptr session = std::make_shared<Session>();
            if (results.find(_field_session_id) != results.end())
            {
                session->set_session_id(results[_field_session_id]);
            }
            if (results.find(_field_user_id) != results.end())
            {
                session->set_user_id(results[_field_user_id]);
            }
            return session;
        }
        catch (const std::exception &e)
        {
            ERR("从缓存中获取会话失败: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    // *8. 从redis删除会话缓存
    void SessionData::removeFromRedis(const std::string &sid)
    {

        try
        {
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            auto key = getCacheKey(sid);
            redis.del(key);
        }
        catch (const std::exception &e)
        {
            ERR("从缓存中删除会话失败: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    // // *9. 发布会话删除消息
    // void SessionData::publishDeleteMsg(const std::string& sid){

    // }
    // *10.通过会话id获取缓存key
    std::string SessionData::getCacheKey(const std::string &sid)
    {
        return _cache_prefix + sid;
    }

}
