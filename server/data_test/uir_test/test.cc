#include <user_identify_role.h>

int main()
{
    // 1. 初始化各项操作句柄·
    // 1.1 数据库操作句柄 缓存句柄 缓存同步句柄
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
    //     // 0. 构造用户身份操作对象
    //     odb::transaction mtx(mysql->begin());
    //     auto &db = mtx.database();
    //     auto rtx = redis->transaction(false, false);
    //     auto r = rtx.redis();

    //     vp_data::UserIdentifyRoleData uir_data(db, r, sync);
    //     // 1. 新增用户角色关系
    //     uir_data.insert("user_id_1",
    //                     vp_data::IdentifyType::ADMIN,
    //                     vp_data::RoleType::NORMAL_ADMIN);
    //     uir_data.insert("user_id_1",
    //                     vp_data::IdentifyType::NORMAL,
    //                     vp_data::RoleType::USER_LOGIN);
    //     mtx.commit();
    // }
    // {
    //     // 2. 获取用户身份角色关系（对比数据库看是否一致）
    //     odb::transaction mtx(mysql->begin());
    //     auto &db = mtx.database();
    //     auto rtx = redis->transaction(false, false);
    //     auto r = rtx.redis();

    //     vp_data::UserIdentifyRoleData uir_data(db, r, sync);
    //     auto uirs = uir_data.list("user_id_1");
    //     for (auto& uir : uirs)
    //     {
    //         std::cout << "identify_type: " << (int)uir.identify_type() << "\t"
    //         << " role_type: " << (int)uir.role_type() << std::endl;
    //     }
    //     mtx.commit();
    // }
    // {
    //     // 3. 判断指定用户是否含有指定的身份/角色关系

    //     odb::transaction mtx(mysql->begin());
    //     auto &db = mtx.database();
    //     auto rtx = redis->transaction(false, false);
    //     auto r = rtx.redis();

    //     vp_data::UserIdentifyRoleData uir_data(db, r, sync);
    //     auto has_admin = uir_data.hasIdentify("user_id_1", vp_data::IdentifyType::ADMIN);
    //     if (has_admin){
    //         std::cout << "user_id_1 has admin" << std::endl;
    //     }else{
    //         std::cout << "user_id_1 has not admin" << std::endl;
    //     }
    //     auto has_login = uir_data.hasRole("user_id_1", vp_data::RoleType::USER_LOGIN);
    //     if (has_login){
    //         std::cout << "user_id_1 has login" << std::endl;
    //     }else{
    //         std::cout << "user_id_1 has not login" << std::endl;
    //     }
    //     mtx.commit();
    // }
    {
        // 4. 删除用户身份角色关系（查看是否数据库与缓存中的数据都已经被删除，并且是否已经收到了缓存同步消息)
        try {
        odb::transaction mtx(mysql->begin());
        auto &db = mtx.database();
        auto rtx = redis->transaction(false, false);
        auto r = rtx.redis();
        vp_data::UserIdentifyRoleData uir_data(db, r, sync);
        uir_data.remove("user_id_1", vp_data::IdentifyType::ADMIN, vp_data::RoleType::UNKONWN);
        mtx.commit();

        
        } catch (const vp_error::VPException& e) {
            std::cout << e.what() << std::endl;
        }
    }

    getchar();
    return 0;
}