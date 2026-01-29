#pragma once
#include <bite_scaffold/odb.h>

#include <bite_scaffold/mq.h>
#include <bite_scaffold/log.h>
#include <bite_scaffold/redis.h>
#include "../common/error.h"
#include "../common/sync.h"
#include "data.h"
#include <data-odb.hxx>


namespace vp_data
{
    class VideoData
    {
    public:
        using ptr = std::shared_ptr<VideoData>;
        VideoData(odb::transaction &mtx, const std::shared_ptr<sw::redis::Redis> &tx,
             const vp_sync::CacheSync::ptr &cache_sync) : 
             _mysql(mtx.database()), _redis(tx), _cache_sync(cache_sync) {}

        void insert(Video &video);
        Video::ptr remove(const std::string &vid);
        Video::ptr get(const std::string &vid);
        Video::ptr getFromDB(const std::string &vid);
        void update(Video::ptr &video);
        std::unordered_map<std::string, Video::ptr> list(const std::vector<std::string> &vids);

    private:
        // 1. 向数据库新增视频信息
        void insertVideoToDB(Video &video);
        // 2. 从数据库获取视频信息
        Video::ptr getVideoFromDB(const std::string &vid);
        // 3. 修改视频信息
        void updateVideoToDB(Video::ptr &video);
        // 4. 删除数据库信息
        void removeVideoFromDB(const std::string &vid);
        // 5. 添加视频信息缓存
        void insertVideoToCache(const Video::ptr &video);
        // 6. 获取视频信息缓存
        Video::ptr getVideoFromCache(const std::string &vid);
        // 7. 删除视频信息缓存
        void removeVideoFromCache(const std::string &vid);
        // 8. 获取视频信息缓存key
        std::string getCacheKey(const std::string &vid);
        // 9. 缓存同步接口
        void syncCache(const std::string &vid);

    private:
        // 缓存前缀
        static const std::string _cache_prefix;
        // 过期时间
        static const unsigned int _expire_time;
        // 视频Id
        static const string _key_video_id;
        // 视频文件Id
        static const string _key_video_fid;
        // 封面文件Id
        static const string _key_cover_fid;
        // 上传用户Id
        static const string _key_uploader_uid;
        // 审核用户Id
        static const string _key_auditor_uid;
        // 视频标题
        static const string _key_video_title;
        // 视频简介
        static const string _key_video_desc;
        //  视频大小
        static const string _key_video_size;
        //  上架时间
        static const string _key_upload_time;
        // 视频播放时间
        static const string _key_video_duration;
        static const string _key_video_status;

    private:
        odb::database &_mysql;
        std::shared_ptr<sw::redis::Redis> _redis;
        vp_sync::CacheSync::ptr _cache_sync;
    };


    class VideoDBData{

        public:
        using ptr = std::shared_ptr<VideoDBData>;

        VideoDBData(odb::transaction& mtx);
        Video::ptr get(const std::string& vid);
        void set(Video::ptr& video);

        private:
        odb::database& _mysql;
    };
}