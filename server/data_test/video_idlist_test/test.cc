#include <video_idlist.h>

int main(){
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
            INF("Delete cache key: {}", key);
        }
    };
    vp_data::CacheSync::ptr sync = std::make_shared<vp_data::CacheSync>(
        mq_client, mqsettings, cb);
    
    {
        // 获取主页信息的测试·列表接口
        odb::transaction mtx(mysql->begin());
        auto rtx = redis->transaction();
        vp_data::VideoIdListData data(mtx, rtx, sync);
        auto list = data.getMainPageList(0, 10);
        for (auto &item : list)
        {
            std::cout << item.id << " " << item.title << std::endl;
        }
        mtx.commit();
    }
    return 0;
}