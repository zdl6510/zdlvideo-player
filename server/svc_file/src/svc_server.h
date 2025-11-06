#pragma once
#include <bite_scaffold/rpc.h>
#include "svc_rpc.h"
#include <bite_scaffold/etcd.h>
#include "svc_data.h"
#include "svc_mq.h"

namespace svc_file
{

    class FileServerBuilder;

    class FileServer
    {
    public:
        using ptr = std::shared_ptr<FileServer>;
        void start();

    private:
        FileServer(const bitesvc::SvcProvider::ptr &provider,
                   const std::shared_ptr<brpc::Server> &server,
                   const FileRemoveMQ::ptr &fileRemoveMQ);

    private:
        // * 将构造函数设置为私有函数，禁止直接构造，使用 FileSererBuilder 类申请友元进行构造
        friend class FileServerBuilder;
        // 1. 服务器注册对象， （需要一直保存，需要进行服务信息的保活）
        bitesvc::SvcProvider::ptr _provider;
        // 2. brpc::server 对象 （需要一直保存 需要接受客户端的信息 对rpc请求做出响应
        std::shared_ptr<brpc::Server> _server;
        // 3. 消息处理对象 fileRemoveMQ （需要一直保存，接受消息队列的消息，进行消息处理）——
        FileRemoveMQ::ptr _fileRemoveMQ;
    };

    struct registry_settings
    {
        std::string registry_addr; // 注册中心的地址
        std::string service_name;  // 服务名称
        std::string service_addr;  /// 服务地址
    };
    class FileServerBuilder
    {
    public:
        FileServerBuilder();
        std::shared_ptr<FileServer> build();
        FileServerBuilder &set_mq_url(const std::string &mq_url);
        FileServerBuilder &set_registry_settings(const registry_settings &registry_settings);
        FileServerBuilder &set_mysql_settings(const biteodb::mysql_settings &mysql_settings);
        FileServerBuilder &set_redis_settings(const biteredis::redis_settings &redis_settings);
        FileServerBuilder &set_mq_settings(const bitemq::declare_settings &mq_settings);
        FileServerBuilder &set_fdfs_settings(const bitefdfs::fdfs_settings &fdfs_settings);
        FileServerBuilder &set_listen_port(unsigned int listen_port);
    private:
        unsigned int _listen_port;  
        std::string _mq_url;
        registry_settings _registry_settings;
        biteodb::mysql_settings _mysql_settings;
        biteredis::redis_settings _redis_settings;
        bitemq::declare_settings _declare_settings;
        bitefdfs::fdfs_settings _fdfs_settings;
    };
}