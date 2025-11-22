// #include <iostream>

#include <bite_scaffold/util.h>
#include <bite_scaffold/log.h>
#include <gflags/gflags.h>
#include "svc_server.h"
DEFINE_int32(log_level, 1, "日志等级: 1-debug;2-info;3-warn;4-error; 6-off");
DEFINE_bool(log_async, false, "日志是否异步");
DEFINE_string(log_format, "[%H:%M:%S][%-7l]: %v", "日志格式");
DEFINE_string(log_path, "stdout", "日志输出目标");

DEFINE_int32(listen_port, 9000, "文件子服务监听端口");

DEFINE_string(mq_url, "amqp://admin:123456@192.168.233.137:5672/", "消息队列地址");

DEFINE_string(registry_center_addr, "http://192.168.233.137:2379", "注册中心地址");
DEFINE_string(service_name, "user", "服务名称");
DEFINE_string(service_addr, "192.168.233.137:9000", "服务地址");

DEFINE_int32(mysql_port, 3306, "mysql端口");
DEFINE_int32(mysql_connection_pool_size, 20, "mysql连接池大小");
DEFINE_string(mysql_host, "192.168.233.137", "mysql服务器地址");
DEFINE_string(mysql_user, "root", "mysql用户名");
DEFINE_string(mysql_passwd, "123456", "mysql密码");
DEFINE_string(mysql_db, "vptest", "mysql数据库名");

DEFINE_int32(redis_port, 6379, "redis端口");
DEFINE_int32(redis_connection_pool_size, 5, "redis连接池大小");
DEFINE_string(redis_host, "192.168.233.137", "redis服务器地址");
DEFINE_string(redis_passwd, "123456", "redis密码");
DEFINE_string(redis_user, "default", "redis用户名");

DEFINE_string(delete_file_queue_info, R"({"exchange": "delete_file_exchange", "type": "direct", "queue": "delete_file_queue", "binding_key": "delete_file_queue"})", "删除文件队列信息");
DEFINE_string(cache_del_queue_info, R"({"exchange": "delete_cache_exchange", "type": "delayed", "queue": "delete_cache_queue", "binding_key": "delete_cache_queue", "delayed_ttl":3})", "删除缓存队列信息");

DEFINE_string(fdfs_tracker_host, "92.168.233.137:22122", "fdfs服务器地址");

// mail
DEFINE_string(mail_username, "19183751812@163.com", "邮箱用户名");
DEFINE_string(mail_password, "LRyf8QbAYXPtDERu", "邮箱验证密码");
DEFINE_string(mail_url, "smtps://smtp.163.com:465", "邮箱url");
DEFINE_string(mail_from, "19183751812@163.com", "邮箱发送客户端");
#include <svc_data.h>

void get_admin_list_test(biteodb::mysql_settings &ms,
                         const biteredis::redis_settings &rs,
                         bitemq::MQClient::ptr &mq_client)
{
    // 现在还是需要进行测试来说明现在应该存在的问题
    svc_user::SvcData sd(ms, rs, mq_client);
    auto list = sd.getAdminList("session_id_3", vp_data::UserStatus::UNKONWN, 0, 5);
    std::cout << "管理员数量: " << list->total << std::endl;
    for (auto &user : list->list)
    {
        std::cout << "用户角色： " << static_cast<int>(user.role_type) << std::endl;
    }
    std::cout << "----------" << std::endl;
    for (auto &user : list->list)
    {
        std::cout << "用户角色： " << static_cast<int>(user.role_type) << std::endl;
        std::cout << "用户id: " << user.user->user_id() << std::endl;
        std::cout << "用户昵称: " << user.user->nickname() << std::endl;
        std::cout << "用户状态: " << static_cast<int>(user.user->status()) << std::endl;
        std::cout << "用户邮箱: " << user.user->email() << std::endl;

        std::cout << "------------" << std::endl;
    }
    std::cout << "----------------------" << std::endl;
}

int main(int argc, char *argv[])
{
    google::ParseCommandLineFlags(&argc, &argv, true);

    biteodb::mysql_settings msettings = {
        .host = FLAGS_mysql_host,
        .user = FLAGS_mysql_user,
        .passwd = FLAGS_mysql_passwd,
        .db = FLAGS_mysql_db,
        .connection_pool_size = (unsigned int)FLAGS_mysql_connection_pool_size};
    biteredis::redis_settings rsettings = {
        .port = FLAGS_redis_port,
        .host = FLAGS_redis_host,
        .user = FLAGS_redis_user,
        .passwd = FLAGS_redis_passwd,
        .connection_pool_size = (size_t)FLAGS_redis_connection_pool_size};

    bitelog::log_settings lsettings = {
        .async = FLAGS_log_async,
        .level = FLAGS_log_level,
        .format = FLAGS_log_format,
        .path = FLAGS_log_path,
    };
    bitecode::mail_settings masettings{
        .username = FLAGS_mail_username,
        .password = FLAGS_mail_password,
        .url = FLAGS_mail_url,
        .from = FLAGS_mail_from,
    };
    svc_user::registry_settings reg_setting{
        .registry_center_addr = FLAGS_registry_center_addr,
        .service_name = FLAGS_service_name,
        .service_addr = FLAGS_service_addr};
    // 初始化全局日志模块
    bitelog::bitelog_init(lsettings);

    svc_user::UserServerBuilder builder;
    auto server = builder.withListenPort(FLAGS_listen_port)
                      .withMqUrl(FLAGS_mq_url)
                      .withRegistrySettings(reg_setting)
                      .withMysqlSettings(msettings)
                      .withRedisSettings(rsettings)
                      .withMailSettings(masettings)
                      .withMqDeclareSettings(FLAGS_delete_file_queue_info)
                      .build();
    // 启动服务
    server->start();
    return 0;
}