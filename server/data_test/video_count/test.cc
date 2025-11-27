#include <video_count.h>
#include <message.pb.h>
vp_data::CacheSync::ptr create_del_sync(bitemq::MQClient::ptr &mq_client, std::shared_ptr<sw::redis::Redis> &redis)
{

    // 4. 实例化缓存同步删除对象
    bitemq::declare_settings mqsettings = {
        .exchange = "delete_cache_exchange",
        .exchange_type = "delayed",
        .queue = "delete_cache_queue",
        .delayed_ttl = 3000};
    auto cb = [&](const char *body, size_t len)
    {
        api_message::DeleteCacheMsg msg;
        if (!msg.ParseFromArray(body, len))
        {
            ERR("Parse delete cache message failed");
            return;
        }
        for (int i = 0; i < msg.key_size(); ++i)
        {
            const std::string &key = msg.key(i);
            redis->del(key);
            INF("收到缓存删除的消息: {}", key);
        }
    };
    vp_data::CacheSync::ptr sync = std::make_shared<vp_data::CacheSync>(
        mq_client, mqsettings, cb);
    return sync;
}

vp_data::CacheSync::ptr create_cache_sync(bitemq::MQClient::ptr &mq_client,
                                          const std::shared_ptr<odb::database> &mysql,
                                          const std::shared_ptr<sw::redis::Redis> &redis,
                                          const vp_data::CacheSync::ptr &delete_sync)
{

    // static void syncCacheToDB(const std::string& vid,
    //         const std::shared_ptr<odb::database>&mysql,
    //         const std::shared_ptr<sw::redis::Redis>& redis,
    //         const CacheSync::ptr &delete_sync);

    // 4. 实例化缓存同步删除对象
    bitemq::declare_settings mqsettings = {
        .exchange = "cache_sync_to_db_exchange",
        .exchange_type = "delayed",
        .queue = "cache_sync_to_db_queue",
        .binding_key = "cache_sync_to_db_key",
        .delayed_ttl = 30000};
    auto cb = [&](const char *body, size_t len)
    {
        api_message::CacheToDBMsg msg;
        if (!msg.ParseFromArray(body, len))
        {
            ERR("Parse delete cache message failed");
            return;
        }
        for (int i = 0; i < msg.video_id_size(); ++i)
        {
            const std::string &key = msg.video_id(i);
            INF("收到缓存同步到数据库的消息: {}", key);
            vp_data::VideoCountData::syncCacheToDB(key, mysql, redis, delete_sync);
        }
    };
    vp_data::CacheSync::ptr sync = std::make_shared<vp_data::CacheSync>(
        mq_client, mqsettings, cb);
    return sync;
}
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

    auto del_sync = create_del_sync(mq_client, redis);

    auto cache_sync = create_cache_sync(mq_client, mysql, redis, del_sync);

    {
        // 首先怎加视频播放量

        odb::transaction mtx(mysql->begin());
        auto rtx = redis->transaction(false, false);
        vp_data::VideoCountData vcd(mtx, rtx, cache_sync);
        auto count = vcd.getCount("video_1");
        std::cout << "play count: " << count->play_count << std::endl;
        std::cout << "like count : " << count->like_count << std::endl;
        std::cout << "---------------------" << std::endl;

        vcd.updatePlayCount("video_1", 1);
        vcd.updatePlayCount("video_1", 1);
        vcd.updateLikeCount("video_1", 2);

        mtx.commit();
    }
    {
        // 获取视频播放量
         odb::transaction mtx(mysql->begin());
        auto rtx = redis->transaction(false, false);
        vp_data::VideoCountData vcd(mtx, rtx, cache_sync);
        auto count = vcd.getCount("video_1");
        std::cout << "play count: " << count->play_count << std::endl;
        std::cout << "like count : " << count->like_count << std::endl;
        std::cout << "---------------------" << std::endl;
        mtx.commit();
    }

    {
        // 检查视频播放量
    }

    getchar();
    return 0;
}