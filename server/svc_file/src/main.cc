#include "svc_server.h"
#include <bite_scaffold/util.h>
DEFINE_int32(listen_port, 8000, "文件子服务兼容端口");
DEFINE_string(mq_url, "amqp://admin:123456@192.168.233.137:5672", "消息队列地址");
DEFINE_string(registry_center_url, "http://192.168.233.137:2379", "消息队列地址");
DEFINE_string(service_name, "file", "服务名称");
DEFINE_string(service_addr, "192.168.233.137:9001", "服务器地址");
// mysql settings
DEFINE_int32(mysql_port, 3306, "数据库连接池大小");
DEFINE_string(mysql_host, "192.168.233.137", "数据库服务器地址");
DEFINE_string(mysql_user, "root", "数据库用户名");
DEFINE_string(mysql_passwd, "123456", "数据库密码");
DEFINE_string(mysql_db, "vptest", "数据库名称");
DEFINE_int32(mysql_connection_pool_size, 5, "数据库连接池大小");

// redis settings
DEFINE_string(redis_host, "192.168.233.137", "redis 服务器地址");
DEFINE_int32(redis_port, 6379, "redis 端口");
DEFINE_int32(redis_connection_pool_size, 5, "redis 连接池大小");
DEFINE_string(redis_passwd, "123456", "redis 密码");
DEFINE_string(redis_user, "default", "redis用户名");
// mq settings
DEFINE_string(delete_queue_info, R"({"exchange": "delete_file_exchange", "type": "direct", "queue" : "delete_file_queue", "binding_key" : "delete_file_queue"})", "删除文件队列信息");

// fdfs settings
DEFINE_string(fdfs_host, "192.168.233.137:22122", "fdfs 服务器地址");

int main()
{

    // 在使用整个项目之前就需要初始化整个日志化模块
    bitelog::bitelog_init();

    biteodb::mysql_settings msettings{
        .host = FLAGS_mysql_host,
        .passwd = FLAGS_mysql_passwd,
        .db = FLAGS_mysql_db,
        .connection_pool_size = static_cast<unsigned int>(FLAGS_mysql_connection_pool_size),
    };
    //  struct redis_settings {
    //     int db = 0;
    //     int port = 6379;
    //     std::string host;
    //     std::string user = "default";
    //     std::string passwd;
    //     size_t connection_pool_size = 3;
    // };
    biteredis::redis_settings rsettings{
        .port = FLAGS_redis_port,
        .host = FLAGS_redis_host,
        .passwd = FLAGS_redis_passwd,
        .connection_pool_size = static_cast<size_t>(FLAGS_redis_connection_pool_size),
    };
    // 为了方便起见，这里直接将这一整个信息直接报装载了这样的一个json字符串中吗，后面可以直接取用
    auto delete_queue_info = biteutil::JSON::unserialize(FLAGS_delete_queue_info);
    if (!delete_queue_info)
    {

        ERR("解析mq信息失败");
        return -1;
    }
    // struct declare_settings {
    //     std::string exchange;
    //     // 交换机类型： direct、fanout、topic、headers、delayed
    //     std::string exchange_type;
    //     std::string queue;
    //     std::string binding_key;
    //     size_t delayed_ttl = 0;

    //     std::string dlx_exchange() const ;
    //     std::string dlx_queue() const;
    //     std::string dlx_binding_key() const ;
    // };
    auto& delete_queue_val = *delete_queue_info;
    bitemq::declare_settings dsettings{
        .exchange = delete_queue_val["exchange"].asString(),
        .exchange_type = delete_queue_val["type"].asString(),
        .queue = delete_queue_val["queue"].asString(),
        .binding_key = delete_queue_val["binding_key"].asString(),
    };

    bitefdfs::fdfs_settings fsettings{
        .trackers = {FLAGS_fdfs_host}};

    svc_file::registry_settings reg_settings{
        .registry_addr = FLAGS_registry_center_url,
        .service_name = FLAGS_service_name,
        .service_addr = FLAGS_service_addr,
    };
    auto builder = svc_file::FileServerBuilder();
    auto server = builder.set_mq_url(FLAGS_mq_url).set_registry_settings(reg_settings).set_mysql_settings(msettings).set_redis_settings(rsettings).set_mq_settings(dsettings).set_fdfs_settings(fsettings).set_listen_port(FLAGS_listen_port).build();
    // 1. 启动服务
    server->start();
    return 0;
}