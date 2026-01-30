#include <user.h>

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

    // 开始测试
    // {
    //     try
    //     {
    //         odb::transaction mtx(mysql->begin());
    //         // mtx.tracer(odb::stderr_tracer);
    //         auto rtx = redis->transaction(false, false);
    //         vp_data::UserData tbl_ud(mtx, rtx, sync);

    //         auto ret = tbl_ud.isExist("zdl@qq.com");
    //         if (ret)
    //         {
    //             std::cout << "zdl@qq.com 已经注册" << std::endl;
    //         }
    //         else
    //         {
    //             std::cout << "zdl@qq.com 未注册" << std::endl;
    //             tbl_ud.insert( "3", "zdl@qq.com");
    //         }

    //         mtx.commit();
    //     }
    //     catch (const vp_error::VPException &e)
    //     {
    //         std::cerr << e.what() << std::endl;
    //     }
    // }

    // {
    //     try{
    //         odb::transaction mtx(mysql->begin());
    //         // mtx.tracer(odb::stderr_tracer);
    //         auto rtx = redis->transaction(false, false);
    //         vp_data::UserData tbl_ud(mtx, rtx, sync);
    //         std::cout << "开始更新信息" << std::endl;
    //         tbl_ud.updatePassword("3", "zdl@1266");
    //         tbl_ud.updateNickname("3", "z");
    //         tbl_ud.updateAvatar("3", "avtar_fid_1");
    //         mtx.commit();
    //     }catch(const vp_error::VPException& e){
    //         std::cerr << e.what() << std::endl;
    //     }
    // }

    // {
    //     try{
    //         odb::transaction mtx(mysql->begin());
    //         // mtx.tracer(odb::stderr_tracer);
    //         auto rtx = redis->transaction(false, false);
    //         vp_data::UserData tbl_ud(mtx, rtx, sync);
    //         std::cout << tbl_ud.verify("z", "zdl@1266") << std::endl;
    //         std::cout << tbl_ud.verify("zdl@qq.com", "zdl@1266") << std::endl;
    //         mtx.commit();
    //     }catch(const vp_error::VPException& e){
    //         std::cerr << e.what() << std::endl;
    //     }
    // }
    // {
    //      try{
    //         odb::transaction mtx(mysql->begin());
    //         // mtx.tracer(odb::stderr_tracer);
    //         auto rtx = redis->transaction(false, false);
    //         vp_data::UserData tbl_ud(mtx, rtx, sync);
    //         std::cout << tbl_ud.verify("zdl", "123456") << std::endl;
    //         std::cout << tbl_ud.verify("zdl@qq.com", "123456") << std::endl;
    //         mtx.commit();
    //     }catch(const vp_error::VPException& e){
    //         std::cerr << e.what() << std::endl;
    //     }
    // }
    // {
    //     try
    //     {
    //         odb::transaction mtx(mysql->begin());
    //         // mtx.tracer(odb::stderr_tracer);
    //         auto rtx = redis->transaction(false, false);
    //         vp_data::UserData tbl_ud(mtx, rtx, sync);

    //         std::unordered_set uid = {"user_id_1",
    //                                   "user_id_2",
    //                                   "user_id_3",
    //                                   "user_id_4"};
    //         for (auto &id : uid)
    //         {
    //             auto user = tbl_ud.getUser(id);
    //             if (user)
    //             {
    //                 std::cout << user->nickname() << std::endl;
    //                 std::cout << user->email() << std::endl;
    //                 std::cout << user->avatar_id() << std::endl;
    //                 std::cout << (int)user->status() << std::endl;
    //                 std::cout << boost::posix_time::to_simple_string(user->register_time()) << std::endl;
    //             }

    //             std::cout << "-------------------------" << std::endl;
    //         }
    //         mtx.commit();
    //     }
    //     catch (const vp_error::VPException &e)
    //     {
    //         std::cerr << e.what() << std::endl;
    //     }
    // }

    try
    {
        odb::transaction mtx(mysql->begin());
        // mtx.tracer(odb::stderr_tracer);
        auto rtx = redis->transaction(false, false);
        vp_data::UserData tbl_ud(mtx, rtx, sync);
// 1 2
        auto users = tbl_ud.getIdentifyUserList(vp_data::UserStatus::ENABLED, vp_data::IdentifyType::ADMIN, 0, 3);
        std::cout << "总数：" << users->total << std::endl;
        for (auto &user : users->list)
        {
            if (user)
            {
                std::cout << user->user_id() << std::endl;
                std::cout << user->nickname() << std::endl;
                std::cout << user->email() << std::endl;
                std::cout << (int)user->status() << std::endl;
                if (user->bakname())
                    std::cout << user->bakname().get() << std::endl;
                if (user->remark()) 
                    std::cout << user->remark().get() << std::endl;
                std::cout << boost::posix_time::to_simple_string(user->register_time()) << std::endl;
            }
        }
        mtx.commit();
    }
    catch (const vp_error::VPException &e)
    {

        std::cerr << e.what() << std::endl;
    }
    getchar();
    return 0;
}