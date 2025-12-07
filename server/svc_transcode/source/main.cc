#include <gflags/gflags.h>
#include "svc_server.h"
DEFINE_int32(log_level, 1, "日志等级: 1-debug;2-info;3-warn;4-error; 6-off");
DEFINE_bool(log_async, false, "日志是否异步");
DEFINE_string(log_format, "[%H:%M:%S][%-7l]: %v", "日志格式");
DEFINE_string(log_path, "stdout", "日志输出目标");

DEFINE_string(mq_url, "amqp://admin:123456@192.168.233.137:5672/", "消息队列地址");

DEFINE_int32(mysql_port, 3306, "mysql端口");
DEFINE_int32(mysql_connection_pool_size, 20, "mysql连接池大小");
DEFINE_string(mysql_host, "192.168.233.137", "mysql服务器地址");
DEFINE_string(mysql_user, "root", "mysql用户名");
DEFINE_string(mysql_passwd, "123456", "mysql密码");
DEFINE_string(mysql_db, "vptest", "mysql数据库名");

DEFINE_string(hls_transcode_queue_info, R"({"exchange": "hls_transcode_exchange", "type": "direct", "queue": "hls_transcode_queue", "binding_key": "hls_transcode_queue"})", "HLS转码队列信息");

DEFINE_int32(hls_time, 10, "HLS切片时间");
DEFINE_string(hls_play_type, "vod", "HLS播放类型");
DEFINE_string(hls_base_url, "http://192.168.233.137:9000/", "HLS文件访问地址");

DEFINE_string(fdfs_tracker_host, "192.168.233.137:22122", "FastDFS Tracker地址");

DEFINE_string(temp_dir, "./temp_path", "临时文件目录");

int main(int argc, char *argv[])
{

    google::ParseCommandLineFlags(&argc, &argv, true);
    bitelog::log_settings lsettings = {
        .async = FLAGS_log_async,
        .level = FLAGS_log_level,
        .format = FLAGS_log_format,
        .path = FLAGS_log_path,
    };

    bitelog::bitelog_init(lsettings);

    biteodb::mysql_settings msettings = {
        .host = FLAGS_mysql_host,
        .user = FLAGS_mysql_user,
        .passwd = FLAGS_mysql_passwd,
        .db = FLAGS_mysql_db,
        .connection_pool_size = (unsigned int)FLAGS_mysql_connection_pool_size};
    auto mysql = biteodb::DBFactory::mysql(msettings);

    bitehls::hls_setttings hsettings = {
        .hls_time = static_cast<size_t>(FLAGS_hls_time),
        .playlist_type = FLAGS_hls_play_type,
    };

    bitefdfs::fdfs_settings fsettings{
        .trackers = {FLAGS_fdfs_tracker_host}};
    bitefdfs::FDFSClient::init(fsettings);
    std::string base_url = FLAGS_hls_base_url;
    std::string temp_path = FLAGS_temp_dir;


    // TranscodeMQ(const SvcData::ptr &svc_data,
    //         const bitehls::HLSTranscoder::ptr &transcoder,
    //         const bitemq::MQClient::ptr &mq_client,
    //         const std::string &temp_path,
    //         const bitemq::declare_settings &transcode_settings,
    //         const std::string &access_url);

    // TranscodeServerBuilder &withMqUrl(const std::string &url);
    //     TranscodeServerBuilder &withTempDir(const std::string &path);
    //     TranscodeServerBuilder &withHLSBaseUrl(const std::string &base_url);
    //     TranscodeServerBuilder &withTranscodeSettings(const std::string &mq_settings);
    //     TranscodeServerBuilder &withMysqlSettings(biteodb::mysql_settings &mysql_settings);
    //     TranscodeServerBuilder &withFdfslSettings(bitefdfs::fdfs_settings &fdfs_settings);
    //     TranscodeServerBuilder &withHlsSettings(bitehls::hls_setttings &hls_settings);
    //     TranscodeServer::ptr build();
    svc_transcode::TranscodeServerBuilder builder;
    auto server = builder.withFdfslSettings(fsettings).
        withHLSBaseUrl(base_url).
        withHlsSettings(hsettings).
        withMqUrl(FLAGS_mq_url).
        withTempDir(temp_path).
        withTranscodeSettings(FLAGS_hls_transcode_queue_info).
        withMysqlSettings(msettings).
        build();

    server->wait();
    return 0;
}