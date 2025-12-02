#include "permission_role.h"

int main()
{
    //
    // 初始化所有基础的操作句柄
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
    // 5. 实例化权限角色数据对象
    {
        // 4. 删除用户身份角色关系（查看是否数据库与缓存中的数据都已经被删除，并且是否已经收到了缓存同步消息)
        // try {
        //     odb::transaction mtx(mysql->begin());
        //     auto &db = mtx.database();
        //     auto rtx = redis->transaction(false, false);
        //     auto r = rtx.redis();
        //     auto prd = std::make_shared<vp_data::PermissionRoleData>(db, r, sync);

        //     // 进行用户操作数据新增
        //     prd->insert("/HttpService/getCode", vp_data::RoleType::UNKONWN);
        //     prd->insert("/HttpService/vcodelogin", vp_data::RoleType::USER_GUEST);
        //     std::vector roles = {vp_data::RoleType::USER_NORMAL, vp_data::RoleType::USER_GUEST};
        //     prd->insert("/HttpService/videoplay", roles);

        //     mtx.commit();
        // } catch (const vp_error::VPException& e) {
        //     std::cout << e.what() << std::endl;
        // }

        // {
        //     odb::transaction mtx(mysql->begin());
        //     auto &db = mtx.database();
        //     auto rtx = redis->transaction(false, false);
        //     auto r = rtx.redis();
        //     auto prd = std::make_shared<vp_data::PermissionRoleData>(db, r, sync);
        //     // 获取指定url的权限角色
        //     auto roles = prd->list("/HttpService/videoplay");
        //     std::cout << "roles: " << std::endl;
        //     for (auto &role : roles) {
        //         std::cout << static_cast<int>(role) << std::endl;
        //     }
        //     mtx.commit();
        // }
        {

            // 删除测试
            odb::transaction mtx(mysql->begin());
            auto &db = mtx.database();
            auto rtx = redis->transaction(false, false);
            auto r = rtx.redis();
            auto prd = std::make_shared<vp_data::PermissionRoleData>(db, r, sync);
            // 删除指定url的权限角色
            prd->remove("/HttpService/videoplay");
            mtx.commit();
        }
    }

    getchar();
    return 0;
}