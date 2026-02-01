#include "svc_server.h"

namespace svc_transcode
{
    TranscodeServerBuilder &TranscodeServerBuilder::withMqUrl(const std::string &url)
    {
        _mq_url = url;
        return *this;
    }
    TranscodeServerBuilder &TranscodeServerBuilder::withTempDir(const std::string &path)
    {
        _temp_dir = path;
        return *this;
    }
    TranscodeServerBuilder &TranscodeServerBuilder::withHLSBaseUrl(const std::string &base_url)
    {
        _hls_base_url = base_url;
        return *this;
    }
    TranscodeServerBuilder &TranscodeServerBuilder::withTranscodeSettings(const std::string &mq_settings)
    {
        auto queue_info = biteutil::JSON::unserialize(mq_settings);
        if (queue_info == false) {
            ERR("queue_info 格式错误");
            std::abort();
        }
// DEFINE_string(hls_transcode_queue_info, R"({"exchange": "hls_transcode_exchange", "type": "direct", "queue": "hls_transcode_queue", "binding_key": "hls_transcode_queue"})", "HLS转码队列信息");

        _transcode_settings = {
            .exchange = (*queue_info)["exchange"].asString(),
            .exchange_type = (*queue_info)["type"].asString(),
            .queue = (*queue_info)["queue"].asString(),
            .binding_key = (*queue_info)["binding_key"].asString()
        };
        return *this;
    }
    TranscodeServerBuilder &TranscodeServerBuilder::withMysqlSettings(biteodb::mysql_settings &mysql_settings)
    {
        _mysql_settings = mysql_settings;
        return *this;
    }
    TranscodeServerBuilder &TranscodeServerBuilder::withFdfslSettings(bitefdfs::fdfs_settings &fdfs_settings)
    {
        _fdfs_settings = fdfs_settings;
        return *this;
    }
    TranscodeServerBuilder &TranscodeServerBuilder::withHlsSettings(bitehls::hls_setttings &hls_settings)
    {
        _hls_settings = hls_settings;
        return *this;
    }
    TranscodeServer::ptr TranscodeServerBuilder::build()
    {
        auto mysql = biteodb::DBFactory::mysql(_mysql_settings);
        auto svc_data = std::make_shared<svc_transcode::SvcData>(mysql);
        auto transcoder = std::make_shared<bitehls::HLSTranscoder>(_hls_settings);
        bitefdfs::FDFSClient::init(_fdfs_settings);
        auto mq_client = bitemq::MQFactory::create<bitemq::MQClient>(_mq_url);
        auto transcode_server = std::make_shared<TranscodeMQ>(svc_data, transcoder, mq_client, _temp_dir, _transcode_settings, _hls_base_url);

        auto server = std::make_shared<TranscodeServer>(transcode_server, mq_client);
        return server;
    }
}