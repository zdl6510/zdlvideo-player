#include <video_idlist.h>
#include <message.pb.h>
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
        // // 获取主页信息的测试·列表接口
        odb::transaction mtx(mysql->begin());
        auto rtx = redis->transaction();
        vp_data::VideoIdListData data(mtx, rtx, sync);
        auto list = data.getMainPageList(0, 5);
        for (auto &item : list)
        {
            std::cout << item << std::endl;
        }
        mtx.commit();
    }

    {

        // 缓存同步的测试
        odb::transaction mtx(mysql->begin());
        auto rtx = redis->transaction();
        vp_data::VideoIdListData data(mtx, rtx, sync);
        
        data.syncMainPageCache("video");
        mtx.commit();
    }


        {
        // // 获取主页信息的测试·列表接口
        odb::transaction mtx(mysql->begin());
        auto rtx = redis->transaction();
        vp_data::VideoIdListData data(mtx, rtx, sync);
        auto list = data.getUserPageList("user_id_1", 0, 5);
        for (auto &item : list)
        {
            std::cout << item << std::endl;
        }
        mtx.commit();
        std::cout << "user page test -----------" << std::endl;
    }

    {
    // //     // // 获取主页信息的测试·列表接口
        odb::transaction mtx(mysql->begin());
        auto rtx = redis->transaction();
        vp_data::VideoIdListData data(mtx, rtx, sync);
        auto list = data.getCatgoryPageList(1, 0, 5);
        for (auto &item : list)
        {
            std::cout << item << std::endl;
        }
        mtx.commit();
        std::cout << "category page test -----------" << std::endl;
    }
    {
        // // 获取主页信息的测试·列表接口
        odb::transaction mtx(mysql->begin());
        auto rtx = redis->transaction();
        vp_data::VideoIdListData data(mtx, rtx, sync);
        auto list = data.getTagPageList(3, 0, 5);
        for (auto &item : list)
        {
            std::cout << item << std::endl;
        }
        mtx.commit();
        std::cout << "Tag page test -----------" << std::endl;
    }

    {
        // 获取主页信息的测试·列表接口·
        // 测试状态列表的获取结果，还有结果的使用 还是中间件使用还是很有必要的 
        odb::transaction mtx(mysql->begin());
        auto rtx = redis->transaction();
        vp_data::VideoIdListData data(mtx, rtx, sync);
        auto list = data.getStatusPageList(vp_data::VideoStatus::ONLINE, 0, 5);
        for (auto &item : list->videos)
        {
            std::cout << item->video_id() << std::endl;
            std::cout << item->upload_time() << std::endl;
        }
        mtx.commit();
        std::cout << "Status page test -----------" << std::endl;
    }

    // 走到这一步·基本上前面所有的缓存基本都已经添加，现在需要开始验证的恰好就是缓存同步 
    {
        odb::transaction mtx(mysql->begin());
        auto rtx = redis->transaction();
        vp_data::VideoIdListData data(mtx, rtx, sync);
        data.syncPageListCache("video_5", "user_id_1", 1, {3,4});
        
        mtx.commit();
        std::cout << "Status page test -----------" << std::endl;
    }
    getchar();
    return 0;
}