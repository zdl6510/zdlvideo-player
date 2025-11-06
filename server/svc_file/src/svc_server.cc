#include "svc_server.h"

namespace svc_file{
    void FileServer::start(){
        _server->RunUntilAskedToQuit();
    }

    FileServer::FileServer
    (const bitesvc::SvcProvider::ptr &provider,
    const std::shared_ptr<brpc::Server> &server,
    const FileRemoveMQ::ptr &fileRemoveMQ)
    : _provider(provider), _server(server), _fileRemoveMQ(fileRemoveMQ)
    {


    }


     FileServerBuilder::FileServerBuilder() = default;

    std::shared_ptr<FileServer> FileServerBuilder::build(){
        // 1. 基于mq_client构造 mq_client对象
        auto mq_client = bitemq::MQFactory::create<bitemq::MQClient>(_mq_url);
        // 2. 基于 mysql_settings & redis_settings & mq_client 构造SvcData对象
        // SVCData(const biteodb::mysql_settings& ms,
        //     const biteredis::redis_settings& rs,
        //     const bitemq::MQClient& mq);
        auto svc_data = std::make_shared<SVCData>(_mysql_settings, _redis_settings, mq_client);
        // 3. 基于 fdfs_settings构造 客户端全局配置
        bitefdfs::FDFSClient::init(_fdfs_settings);
        // 4. 基于SvcData and mq_settings 构造FileRemoveMQ对象
        //  FileRemoveMQ(SVCData::ptr svc_data,
        //              const bitemq::MQClient::ptr &mq_client,
        //              const bitemq::declare_settings &settings);
        auto fileRemoveMQ = std::make_shared<FileRemoveMQ>(svc_data, mq_client, _declare_settings);
        // 5。 基于reg_settings 构造 svcProvider对象
        auto provider = std::make_shared<bitesvc::SvcProvider>(_registry_settings.registry_addr, 
            _registry_settings.service_name, _registry_settings.service_addr);
        // 6. 基于 SvcData 构造 fileServiceImpl对象
        auto file_server_impl = new FileServiceImpl(svc_data);
        // 7. 基于 fileServiceImpl 构造 brpc::Server对象
        auto server = std::make_shared<brpc::Server>(); 
        int ret = server->AddService(file_server_impl, brpc::SERVER_OWNS_SERVICE);
        if (ret != 0) {
            LOG(ERROR) << "Fail to add service";
            abort();
        }
        brpc::ServerOptions options;
        options.idle_timeout_sec = -1;
        ret = server->Start(_listen_port, &options);
        if (ret != 0) {
            LOG(ERROR) << "Fail to start server";
            abort();
        }
        // 注册服务
        provider.operator->()->registry();
        // 8. 基于 SvcProvider & fileRemoveMQ & brpc::Server 构造FileServer对象
                // FileServer(const bitesvc::SvcProvider::ptr &provider,
                //    const std::shared_ptr<brpc::Server> &server,
                //    const FileRemoveMQ::ptr &fileRemoveMQ);
        auto file_server = new FileServer(provider, server, fileRemoveMQ);
        return std::make_shared<FileServer>(*file_server);
    }

    FileServerBuilder &FileServerBuilder::set_registry_settings(const registry_settings &registry_settings){
        _registry_settings = registry_settings;
        return *this;
    }

    FileServerBuilder &FileServerBuilder::set_mysql_settings(const biteodb::mysql_settings &mysql_settings){
        _mysql_settings = mysql_settings;
        return *this;
    }
    FileServerBuilder &FileServerBuilder::set_redis_settings(const biteredis::redis_settings &redis_settings){
        _redis_settings = redis_settings;
        return *this;

    }
    FileServerBuilder &FileServerBuilder::set_mq_url(const std::string &mq_url){
        _mq_url = mq_url;
        return *this;
    }
    FileServerBuilder &FileServerBuilder::set_mq_settings(const bitemq::declare_settings &declare_settings){
        _declare_settings = declare_settings;
        return *this;

    }
    FileServerBuilder &FileServerBuilder::set_fdfs_settings(const bitefdfs::fdfs_settings &fdfs_settings){
        _fdfs_settings = fdfs_settings;
        return *this;
    }
    FileServerBuilder &FileServerBuilder::set_listen_port(unsigned int listen_port){
        _listen_port = listen_port;
        return *this;
    }

}