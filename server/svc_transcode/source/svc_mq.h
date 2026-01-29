#pragma once
#include "svc_data.h"
#include "svc_work.h"
#include <bite_scaffold/util.h>
#include <bite_scaffold/mq.h>
#include <bite_scaffold/log.h>
#include <bite_scaffold/hls.h>
#include <bite_scaffold/fdfs.h>

namespace svc_transcode
{

    class TranscodeMQ
    {
    public:
        using ptr = std::shared_ptr<TranscodeMQ>;
        TranscodeMQ(const SvcData::ptr &svc_data,
                    const bitehls::HLSTranscoder::ptr &transcoder,
                    const bitemq::MQClient::ptr &mq_client,
                    const std::string &temp_path,
                    const bitemq::declare_settings &transcode_settings,
                    const std::string &access_url);
        bool transcode(const std::string& vid);
    private:
        // 回调函数
        void callback(const char *body, size_t len);
        
        std::string _access_url;
        std::string _temp_path; // 临时文件存放路径，存放下载的下来的视频文件 以及转码处理时生成的文件
        SvcData::ptr _svc_data;
        SvcWorker::ptr _svc_worker; // 转码处理线程
        bitehls::HLSTranscoder::ptr _transcoder;
        bitemq::Subscriber::ptr _subscriber; // 消息订阅者对象
    };
}