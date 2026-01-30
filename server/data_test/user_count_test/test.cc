
#include <user_count.h>

int main(){


     bitelog::bitelog_init();
    // 1. 实例化消息队列客户端对象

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
    // 1. 初始化各项数据句柄
    {
        // 获取用户统计数据
        odb::transaction mt(mysql->begin());
        auto rt = redis->transaction();
        vp_data::UserCountData::ptr usc = std::make_shared<vp_data::UserCountData>(mt, rt);

        auto uc = usc->getCount("u1");;
        std::cout << "followed_count: " << uc->followed_count << std::endl;
        std::cout << "follower_count: " << uc->follower_count << std::endl;
        std::cout << "video_play_count: " << uc->vplay_count << std::endl;
        std::cout << "video_like_count: " << uc->vlike_count << std::endl;
        mt.commit();
    }
    return 0;
}