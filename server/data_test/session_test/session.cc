#include "session.h"

int main()
{

    bitelog::bitelog_init();
    // 1. 实例化消息队列客户端对象
    const std::string url = "amqp://admin:123456@192.168.233.137:5672";
    auto mq_client = bitemq::MQFactory::create<bitemq::MQClient>(url);
    // 2. 实例化 数据库操作对象
    biteodb::mysql_settings msettings = {
        .host = "192.168.233.137",
        .passwd = "123456",
        .db = "vptest",
        .connection_pool_size = 5};

    auto mysql = biteodb::DBFactory::mysql(msettings);
    // 3. 实例化缓存对象
    biteredis::redis_settings rsettings = {
        .host = "192.168.233.137",
        .passwd = "123456",
        .connection_pool_size = 3};
    auto redis = biteredis::RedisFactory::create(rsettings);
    // 4. 实例化缓存同步删除对象
    auto sync = vp_data::RemoveCacheFactory::create(mq_client, redis);
    // 5. 实例化会话数据操作对象
    // SessionData(odb::database& db, sw::redis::Redis& redis, RemoveCache::ptr& sync);
    // 6， 进行功能测试

    {
        // 新增会话数据
        // !!!  必须要在事务的基础上创建操作句柄这样才能避免线程安全问题
        odb::transaction mtx(mysql->begin());
        auto &db = mtx.database();
        auto rtx = redis->transaction(false, false);
        auto r = rtx.redis();
        vp_data::SessionData tbl_session(db, r, sync);

        // 新增会话数据，检查创建的句柄是否正常
        vp_data::Session ss("session_id_1");
        try
        {
            tbl_session.insert(ss);
        }
        catch (const std::exception &e)
        {
            WRN(e.what());
        }
        mtx.commit();
    }
    {
        odb::transaction mtx(mysql->begin());
        auto &db = mtx.database();
        auto rtx = redis->transaction(false, false);
        auto r = rtx.redis();
        vp_data::SessionData tbl_session(db, r, sync);
        // 获取会话数据
        try
        {
            auto ss = tbl_session.selectBySid("session_id_1");

            if (ss)
            {
                DBG("session_id: {}, user_id: {}", ss->session_id(), *ss->user_id());
            }
        }
        catch (const std::exception &e)
        {
            WRN(e.what());
        }
        mtx.commit();
    }
    INF("----------------------------");
    {
        odb::transaction mtx(mysql->begin());
        auto &db = mtx.database();
        auto rtx = redis->transaction(false, false);
        auto r = rtx.redis();
        vp_data::SessionData tbl_session(db, r, sync);
        // 更新会话数据
        try
        {
            auto ss = tbl_session.selectBySid("session_id_1");

            if (ss)
            {
                ss->set_user_id(odb::nullable<std::string>());
                tbl_session.update(*ss);
            }
        }
        catch (const std::exception &e)
        {
            WRN(e.what());
        }

        // 接下来就开始更新
        INF("回车退出程序");
        getchar();
        mtx.commit();
    }
    INF("--------test remove session data -----------");
    {
        // 删除会话数据 (会话id删除数据)
        
        odb::transaction mtx(mysql->begin());
        auto &db = mtx.database();
        auto rtx = redis->transaction(false, false);
        auto r = rtx.redis();
        vp_data::SessionData tbl_session(db, r, sync);
        try{
            tbl_session.removeBySid("session_id_1");
        }catch(const std::exception& e){
            DBG(e.what());
        }

        mtx.commit();
    }
    {
        // 同步删除会话数据 (用户id删除数据)
        // 我们先来创造几条假数据
        odb::transaction mtx(mysql->begin());
        auto &db = mtx.database();
        auto rtx = redis->transaction(false, false);
        auto r = rtx.redis();
        vp_data::SessionData tbl_session(db, r, sync);
        try{
            tbl_session.removeByUid("3");
        }catch(const std::exception& e){
            DBG(e.what());
        }
        mtx.commit();
    }
    return 0;
}