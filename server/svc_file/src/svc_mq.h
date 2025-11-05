#pragma once
#include "svc_data.h"
#include <bite_scaffold/log.h>
#include <bite_scaffold/mq.h>
#include <bite_scaffold/fdfs.h>

namespace svc_file
{

    class FileRemoveMQ
    {
    public:
        using ptr = std::shared_ptr<FileRemoveMQ>;
        // 实例化类成员对象 ,在实例化 _subscriber对象时,需要先声明交换机再进行消息订阅
        FileRemoveMQ(SVCData::ptr svc_data,
                     const std::shared_ptr<bitefdfs::FDFSClient> &fdfs_client,
                     const bitemq::MQClient::ptr &mq_client,
                     const bitemq::declare_settings &settings);

    private:
        // 订阅消息队列消息的回调函数, 获取/删除/新增文件元数据
        void callback(const char *body, size_t len);

    private:
        // 业务的数据操作对象，接收消息，删除文件数据和文件元信息
        SVCData::ptr _svc_data;
        // 文件存储服务客户端对象，上传下载文件数据
        // * 但是 fdfs是一个纯方法类,不需要实例化对对象,直接就可以使用
        // 消息队列订阅者订阅文件删除消息进行处理
        bitemq::Subscriber::ptr _subscriber; // 消息订阅对象
    };
}