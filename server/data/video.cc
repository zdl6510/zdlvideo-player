#include "video.h"
#include <message.pb.h>
// #include <thread>
namespace vp_data
{
    const std::string VideoData::_cache_prefix = "cache_video_";
    unsigned const int VideoData::_expire_time = 3600;
    const string VideoData::_key_video_id = "videoId";
    const string VideoData::_key_video_fid = "videoFileId";
    const string VideoData::_key_cover_fid = "photoFileId";
    const string VideoData::_key_uploader_uid = "userId";
    const string VideoData::_key_auditor_uid = "checkerId";
    const string VideoData::_key_video_title = "videoTitle";
    const string VideoData::_key_video_desc = "videoDesc";
    const string VideoData::_key_video_size = "videoSize";
    const string VideoData::_key_upload_time = "videoUpTime";
    const string VideoData::_key_video_duration = "videoDuration";
    const string VideoData::_key_video_status = "videoStatus";

    void VideoData::insert(Video &video)
    {
        try
        {
            insertVideoToDB(video);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("Insert video failed, reason: {}-{}", video.video_id(), e.what());
            throw;
        }
    }
    Video::ptr VideoData::remove(const std::string &vid)
    {
        try
        {
            auto video = get(vid);
            if (video)
            {
                removeVideoFromCache(vid);
                removeVideoFromDB(vid);
                syncCache(vid);
            }
            return video;
        }
        catch (const vp_error::VPException &e)
        {
            ERR("Remove video failed, reason: {}-{}", vid, e.what());
            throw;
        }
    }
    Video::ptr VideoData::get(const std::string &vid)
    {
        try
        {
            // 1. 先从缓存获取视频信息
            auto video = getVideoFromCache(vid);
            if (video)
            {
                return video;
            }
            // 2. 缓存没有则从数据库获取视频信息
            video = getVideoFromDB(vid);
            if (video)
            {
                // 3. 将视频信息添加到缓存
                insertVideoToCache(video);
            }
            else
            {
                ERR("Video not exists, vid: {}", vid);
            }
            return video;
        }
        catch (const vp_error::VPException &e)
        {
            ERR("Get video failed, reason: {}-{}", vid, e.what());
            throw;
        }
    }
    Video::ptr VideoData::getFromDB(const std::string &vid)
    {
        return getVideoFromDB(vid);
    }
    void VideoData::update(Video::ptr &video)
    {
        updateVideoToDB(video);
        removeVideoFromCache(video->video_id());
        syncCache(video->video_id());
    }
    std::unordered_map<std::string, Video::ptr> VideoData::list(const std::vector<std::string> &vids)
    {
        std::unordered_map<string, Video::ptr> result;
        for (const auto &vid : vids)
        {
            auto video = get(vid);
            if (video)
                result[vid] = video;
            else
                WRN("Video not exists, vid: {}", vid);
        }
        return result;
    }
    // 1. 向数据库新增视频信息
    void VideoData::insertVideoToDB(Video &video)
    {
        try
        {
            _mysql.persist(video);
        }
        catch (const odb::exception &e)
        {
            ERR("Insert video to DB failed, reason: {}-{}", video.video_id(), e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // 2. 从数据库获取视频信息
    Video::ptr VideoData::getVideoFromDB(const std::string &vid)
    {
        try
        {
            using Query = odb::query<Video>;
            Video::ptr video(_mysql.query_one<Video>(Query::video_id == vid));
            return video;
        }
        catch (const odb::exception &e)
        {
            ERR("Get video from DB failed, reason: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
        return nullptr;
    }
    // 3. 修改视频信息
    void VideoData::updateVideoToDB(Video::ptr &video)
    {
        try
        {
            _mysql.update(*video);
        }
        catch (const odb::exception &e)
        {
            ERR("Update video to DB failed, reason: {}-{}", video->video_id(), e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // 4. 删除数据库信息
    void VideoData::removeVideoFromDB(const std::string &vid)
    {
        try
        {
            using Query = odb::query<Video>;
            _mysql.erase_query<Video>(Query::video_id == vid);
        }
        catch (const odb::exception &e)
        {
            ERR("Remove video from DB failed, reason: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // 5. 添加视频信息缓存
    void VideoData::insertVideoToCache(const Video::ptr &video)
    {
        // 1. 获取缓存key
        std::string cache_key = getCacheKey(video->video_id());
        // 2. 根据视频信息构建一个hash
        std::unordered_map<std::string, std::string> video_info;
        video_info[_key_video_id] = video->video_id();
        video_info[_key_video_fid] = video->video_fid();
        video_info[_key_cover_fid] = video->cover_fid();
        video_info[_key_uploader_uid] = video->uploader_uid();
        if (video->auditor_uid())
        {
            video_info[_key_auditor_uid] = *video->auditor_uid();
        }
        video_info[_key_video_title] = video->title();
        if (video->summary())
            video_info[_key_video_desc] = *video->summary();
        video_info[_key_video_size] = std::to_string(video->size());
        video_info[_key_upload_time] = boost::posix_time::to_simple_string(video->upload_time());
        video_info[_key_video_duration] = std::to_string(video->duration());
        video_info[_key_video_status] = std::to_string(static_cast<int>(video->status()));
        // 3. 将hash写入缓存
        try
        {
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.hmset(cache_key, video_info.begin(), video_info.end());
            redis.expire(cache_key, _expire_time);
        }
        catch (const sw::redis::Error &e)
        {
            ERR("Insert video to cache failed, reason: {}-{}", video->video_id(), e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    // 6. 获取视频信息缓存
    Video::ptr VideoData::getVideoFromCache(const std::string &vid)
    {
        try
        {
            std::unordered_map<std::string, std::string> video_info;
            std::string cache_key = getCacheKey(vid);
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.hgetall(cache_key, std::inserter(video_info, video_info.begin()));
            if (video_info.empty())
            {
                // throw vp_error::VPException(vp_error::VpError::VIDEO_NOT_EXISTS);
                return nullptr;
            }
            Video::ptr video = std::make_shared<Video>();
            // video_info[_key_video_id] = video->video_id();
            video->set_video_id(video_info[_key_video_id]);
            // video_info[_key_video_fid] = video->video_fid();
            video->set_video_fid(video_info[_key_video_fid]);
            // video_info[_key_cover_fid] = video->cover_fid();
            video->set_cover_fid(video_info[_key_cover_fid]);
            // video_info[_key_uploader_uid] = video->uploader_uid();
            video->set_uploader_uid(video_info[_key_uploader_uid]);
            // if (video->auditor_uid())
            // {
            //     video_info[_key_auditor_uid] = *video->auditor_uid();
            // }
            video->set_auditor_uid(video_info[_key_auditor_uid]);
            // video_info[_key_video_title] = video->title();
            video->set_title(video_info[_key_video_title]);
            // if (video->summary())
            //     video_info[_key_video_desc] = *video->summary();
            video->set_summary(video_info[_key_video_desc]);
            // video_info[_key_video_size] = std::to_string(video->size());
            video->set_size(std::stoul(video_info[_key_video_size]));
            // video_info[_key_upload_time] = boost::posix_time::to_simple_string(video->upload_time());
            video->set_upload_time(boost::posix_time::time_from_string(video_info[_key_upload_time]));
            // video_info[_key_video_duration] = std::to_string(video->duration());
            video->set_duration(std::stoul(video_info[_key_video_duration]));
            // video_info[_key_video_status] = std::to_string(static_cast<int>(video->status()));
            video->set_status(static_cast<VideoStatus>(std::stoi(video_info[_key_video_status])));
            return video;
        }
        catch (const std::exception &e)
        {
            ERR("Get video from cache failed, reason: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
        return nullptr;
    }
    // 7. 删除视频信息缓存
    void VideoData::removeVideoFromCache(const std::string &vid)
    {
        try
        {
            std::string cache_key = getCacheKey(vid);
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.del(cache_key);
        }
        catch (const sw::redis::Error &e)
        {
            ERR("Remove video from cache failed, reason: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    // 8. 获取视频信息缓存key
    std::string VideoData::getCacheKey(const std::string &vid)
    {
        return _cache_prefix + vid;
    }
    void VideoData::syncCache(const std::string &vid)
    {
        // 1. 组织缓存key
        std::string cache_key = getCacheKey(vid);

        // 3. 发布延迟同步删除消息
        _cache_sync->sync(cache_key);
    }

    VideoDBData::VideoDBData(odb::transaction &mtx):_mysql(mtx.database())
    {

    }
    Video::ptr VideoDBData::get(const std::string &vid)
    {
        try{
            Video::ptr video(_mysql.query_one<Video>(odb::query<Video>::video_id == vid));
            if (video == nullptr) throw vp_error::VPException(vp_error::VpError::VIDEO_NOT_EXISTS);
            return video;
        }catch(const vp_error::VPException &e){
            ERR("Get video failed, reason: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }catch(const std::exception &e){
            ERR("Get video failed, reason: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    void VideoDBData::set(Video::ptr &video)
    {
        auto vid = video->video_id();
        try{
            _mysql.update(*video);
        }catch(const vp_error::VPException &e){
            ERR("update video failed, reason: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }catch(const std::exception &e){
            ERR("update video failed, reason: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }

}