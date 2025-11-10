#include <follow.h>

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
    // {
    //     try {
    //     odb::transaction mtx(mysql->begin());
    //     auto &db = mtx.database();
    //     vp_data::FollowData follow_data(db);
    //     vp_data::Follow follow("follower_1", "followed_1");
    //     follow_data.insert(follow);
    //     follow_data.insert("followed_1", "follower_1");
    //     follow_data.insert("user_1", "user_2");
    //     follow_data.insert("user_2", "user_1");
    //     mtx.commit();
    //     }catch(const odb::exception& e){
    //         std::cerr << e.what() << std::endl;
    //     }

    // }

    {
        try {
        odb::transaction mtx(mysql->begin());
        auto &db = mtx.database();
        vp_data::FollowData follow_data(db);
        follow_data.remove("user_1", "user_2");
        mtx.commit();
        }catch(const odb::exception& e){
            std::cerr << e.what() << std::endl;
        }

    }

    {
        try {
        odb::transaction mtx(mysql->begin());
        auto &db = mtx.database();
        vp_data::FollowData follow_data(db);
        std::cout << follow_data.is_followed("user_2", "user_1") << std::endl;
        std::cout << follow_data.is_followed("user_2", "user_3") << std::endl;
        std::cout << follow_data.is_followed("followed_1", "follower_1") << std::endl;
        std::cout << follow_data.is_followed("followed_2", "follower_2") << std::endl;

        mtx.commit();
        }catch(const odb::exception& e){
            std::cerr << e.what() << std::endl;
        }

    }

        getchar();

    return 0;
}