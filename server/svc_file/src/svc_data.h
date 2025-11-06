#pragma once

#include <file.h>
#include <session.h>
#include "../../data/remove_cache.h"
    
namespace svc_file{

    class SVCData{
        public:
        using ptr = std::shared_ptr<SVCData>;
        SVCData(const biteodb::mysql_settings& ms,
            const biteredis::redis_settings& rs,
            const bitemq::MQClient::ptr& mq);

        std::optional<std::string> getSessionUser(const std::string& session_id);
        // 新增文件元信息
        bool newFileMeta(vp_data::File& file);
        // 删除文件元信息
        bool removeFileMeta(const std::string& file_id);
        // 获取文件原信息
        vp_data::File::ptr getFileMeta(const std::string& file_id);

        private:
        private:
        std::shared_ptr<sw::redis::Redis> _redis;
        std::shared_ptr<odb::database> _db;
        vp_data::RemoveCache::ptr _cache_sync;
    };
}