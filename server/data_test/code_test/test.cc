#include <verify_code.h>

int main()
{

    // 初始化
    // 日志初始化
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
    // 插入验证码
    {
        try
        {
            auto rtx = redis->transaction();
            vp_data::VerifyCodeData cache_vcd(rtx);
            cache_vcd.insert("session_id_1", "code_id_1", "1357");
        }
        catch (const vp_error::VPException &e)
        {
            ERR("{}", e.what());
        }
    }

    {
        // 获取验证码
        try
        {
            auto rtx = redis->transaction();
            vp_data::VerifyCodeData cache_vcd(rtx);
            auto vcd = cache_vcd.get("code_id_1");
            if (vcd)
            {
                std::cout << vcd->code << std::endl;
                std::cout << vcd->session_id << std::endl;
                std::cout << vcd->code_id << std::endl;
            }
        }
        catch (const vp_error::VPException &e)
        {
            ERR("{}", e.what());
        }
    }
    getchar();
    {
        // 删除验证码
        try
        {
            auto rtx = redis->transaction();
            vp_data::VerifyCodeData cache_vcd(rtx);
            cache_vcd.remove("code_id_1");
        }
        catch (const vp_error::VPException &e)
        {
            ERR("{}", e.what());
        }
    }
    return 0;
}