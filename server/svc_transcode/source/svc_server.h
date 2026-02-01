#pragma once
#include "svc_mq.h"

namespace svc_transcode
{

    class TranscodeServer
    {
    public:
        using ptr = std::shared_ptr<TranscodeServer>;
        TranscodeServer(const TranscodeMQ::ptr &tmq, const bitemq::MQClient::ptr mq_client) : _tmq(tmq), _mq_client(mq_client) {}

        void wait(){_mq_client->wait();}

    private:
        TranscodeMQ::ptr _tmq;
        bitemq::MQClient::ptr _mq_client;

    };

    class TranscodeServerBuilder
    {
    public:
        TranscodeServerBuilder() = default;
        ~TranscodeServerBuilder() = default;

        TranscodeServerBuilder &withMqUrl(const std::string &url);
        TranscodeServerBuilder &withTempDir(const std::string &path);
        TranscodeServerBuilder &withHLSBaseUrl(const std::string &base_url);
        TranscodeServerBuilder &withTranscodeSettings(const std::string &mq_settings);
        TranscodeServerBuilder &withMysqlSettings(biteodb::mysql_settings &mysql_settings);
        TranscodeServerBuilder &withFdfslSettings(bitefdfs::fdfs_settings &fdfs_settings);
        TranscodeServerBuilder &withHlsSettings(bitehls::hls_setttings &hls_settings);
        TranscodeServer::ptr build();

    private:
        std::string _mq_url;
        std::string _temp_dir;
        std::string _hls_base_url;
        bitemq::declare_settings _transcode_settings;
        biteodb::mysql_settings _mysql_settings;
        bitefdfs::fdfs_settings _fdfs_settings;
        bitehls::hls_setttings _hls_settings;
    };
}