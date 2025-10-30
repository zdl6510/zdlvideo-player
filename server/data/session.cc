#include "session.h"



namespace vp_data{
    SessionData::SessionData(odb::database& db, sw::redis::Redis& redis, bitmq::Publisher::ptr& mq)
        : _db(db), _redis(redis), _mq(mq)
    {}

    void SessionData::insert(Session& session)
    {
        insertToDb(session);
        insertToRedis(session);
    }
        // 1. 新增数据库会话
        void SessionData::insert(Session& session){

        }
        // 2. 更新数据库会话，并删除会话缓存，发布删除消息
        void SessionData::update(Session& session){

        }
        // 3. 通过会话 id删除数据库， 删除会话缓存，发布删除消息
        void SessionData::removeBySid(const std::string& sid){

        }
        // 4. 通过用户 id删除数据库， 删除会话缓存，发布删除消息
        void SessionData::removeByUid(const std::string& uid){

        }
        // 5. 通过会话 id获取会话(优先从缓存获取，缓存未命中，从数据库获取)
        Session::ptr SessionData::selectBySid(const std::string& sid){

        }


        private:
        // 定义私有结构
        // * 1. 向数据库添加会话信息
        void SessionData::insertToDb(Session& session){
            _db.persist(session);
        }
        // * 2. 从数据库获取会话id
        Session::ptr SessionData::selectFromDb(const std::string& sid){

        }
        // * 3. 修改数据库会话信息
        void SessionData::updateToDb(Session& session){

        }
        // *4. 通过会话id删除数据库会话
        void SessionData::removeBySidFromDb(const std::string& sid){

        }
        // *5. 通过用户id删除数据库会话
        void SessionData::removeByUidFromDb(const std::string& uid){

        }
        // *6. 向redis添加会话缓存
        void SessionData::insertToRedis(Seesion& session){

        }
        // *7. 从redis获取会话缓存
        Session::ptr SessionData::selectFromRedis(const std::string& sid){

        }
        // *8. 从redis删除会话缓存
        void SessionData::removeFromRedis(const std::string& sid){

        }
        // *9. 发布会话删除消息
        // void SessionData::publishDeleteMsg(const std::string& sid){

        // }
        // *10.通过会话id获取缓存key
        std::string SessionData::getCacheKey(const std::string& sid){
            return _cache_prefix + sid;
        }

}


