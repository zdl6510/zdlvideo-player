
#pragma once
#include <bite_scaffold/odb.h>
#include <cache_sync.h>
#include <bite_scaffold/mq.h>
#include <bite_scaffold/log.h>
#include <bite_scaffold/redis.h>
#include "../common/error.h"
#include "data.h"
#include <data-odb.hxx>

namespace vp_data{


    class VideoCountData{
        public:
        using ptr = std::shared_ptr<VideoCountData>;
        VideoCountData(odb::transaction& mtx, sw::redis::Transaction& rtx,
        CacheSync::ptr& cache_delete_sync, CacheSync::ptr& cache_to_db_sync)
        : _mysql(mtx.database()), _redis(rtx.redis()), _rtx(rtx),
        _cache_sync(cache_delete_sync) {}
        VideoCount::ptr get(const std::string& vid);
        // count 要增加或减少数据 而不是设置数据
        VideoCount::ptr getCount(const std::string& vid);
        void updatePlayCount(const std::string& vid, const size_t& count);
        void updateLikeCount(const std::string& vid, const size_t& count);
        static void syncCacheToDB(const std::string& vid, 
            const std::shared_ptr<odb::database>&mysql, 
            const std::shared_ptr<sw::redis::Redis>& redis,
            const CacheSync::ptr &delete_sync);
        private:
        // 1. 修改缓存视频的播放量
        void upadtePlayCountToCache(const std::string& vid, const size_t& count);
        // 2. 修改缓存视频点赞数
        void upadteLikeCountToCache(const std::string& vid, const size_t& count);
        // 3. 从数据库获取视频点赞数
        VideoCount::ptr getVideoCountFromDB(const std::string& vid);
        // 4. 从缓存获取视频点赞数
        VideoCount::ptr getVideoCountFromCache(const std::string& vid);
        // 5. 添加视频统计缓存
        void insertVideoCountToCache(const std::string& vid, const VideoCount::ptr& vc);
        // 7. 删除视频统计缓存
        void removeVideoCountFromCache(const std::string& vid);
        // 8. 获取视频统计缓存key
        static std::string getCacheKey(const std::string& vid);
        // 9. 缓存同步接口
        void syncCache  (const std::string& vid);
        private:
        static const std::string _cache_prefix;
        static const std::string _key_play_count;
        static const std::string _key_like_count;
        odb::database& _mysql;
        sw::redis::Redis _redis;
        sw::redis::Transaction &_rtx;
        CacheSync::ptr _cache_sync;
       
    };
}