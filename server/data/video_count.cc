#include "video_count.h"
#include <message.pb.h>
namespace vp_data
{

    const std::string VideoCountData::_cache_prefix = "video_count_";
    const std::string VideoCountData::_key_play_count = "playCount";
    const std::string VideoCountData::_key_like_count = "likeCount";
    VideoCount::ptr VideoCountData::getCount(const std::string &vid)
    {
        auto count = getVideoCountFromCache(vid);
        if (count)
            return count;
        count = getVideoCountFromDB(vid);
        if (count)
        {
            ERR("Video count do not exist, vid: {}", vid);
        }
        return count;
    }
    void VideoCountData::updatePlayCount(const std::string &vid, const size_t &count)
    {
        upadtePlayCountToCache(vid, count);
    }
    void VideoCountData::updateLikeCount(const std::string &vid, const size_t &count)
    {
        upadteLikeCountToCache(vid, count);
    }

    // 1. 修改缓存视频的播放量
    void VideoCountData::upadtePlayCountToCache(const std::string &vid, const size_t &count)
    {
        while (true)
        {
            try
            {
                // 1. 获取缓存key
                auto key = getCacheKey(vid);
                // 2. 进行缓存监控
                _redis.watch(key);
                // 3. 判断缓存是否存在
                bool res = _redis.exists(key);
                if (res)
                {
                    // 5. 缓存存在就直接修改缓存，膝下改后添加缓存
                    _rtx.hincrby(key, _key_play_count, count);
                    // 6. 启动事务
                    _rtx.exec();
                    return;
                }
                // 4. 如果缓存不存在，从数据库加载 修改后 添加缓存
                else
                {
                    auto vc = getVideoCountFromDB(vid);
                    if (!vc)
                    {
                        ERR("从数据库加载视频数据失败：{}", vid);
                        throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
                    }
                    vc->play_count += count;
                    std::unordered_map<std::string, std::string> count_info;
                    count_info[_key_play_count] = std::to_string(vc->play_count);
                    ;
                    count_info[_key_like_count] = std::to_string(vc->like_count);
                    ;
                    // 6. 启动事务
                    _rtx.hmset(key, count_info.begin(), count_info.end()).exec();
                    // 数据添加到缓存之后 不要忘记 发布延迟同步消息
                    syncCache(vid);
                    return;
                }
            }
            // 5. 缓存存在就直接修改缓存，膝下改后添加缓存

            // 6. 启动事务

            catch (const sw::redis::WatchError &e)
            {
                ERR("updating the data cache error, while watching the key: {}-{}", vid, e.what());
                throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
            }
            catch (const std::exception &e)
            {
                ERR("Update play count to cache failed, reason: {}-{}", vid, e.what());
                throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
            }
        }
    }
    // 2. 修改缓存视频点赞数
    void VideoCountData::upadteLikeCountToCache(const std::string &vid, const size_t &count)
    {
        while (true)
        {
            try
            {
                // 1. 获取缓存key
                auto key = getCacheKey(vid);
                // 2. 进行缓存监控
                _redis.watch(key);
                // 3. 判断缓存是否存在
                bool res = _redis.exists(key);
                if (res)
                {
                    // 5. 缓存存在就直接修改缓存，膝下改后添加缓存
                    _rtx.hincrby(key, _key_like_count, count);
                    // 6. 启动事务
                    _rtx.exec();
                    return;
                }
                // 4. 如果缓存不存在，从数据库加载 修改后 添加缓存
                else
                {
                    auto vc = getVideoCountFromDB(vid);
                    if (!vc)
                    {
                        ERR("从数据库加载视频数据失败：{}", vid);
                        throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
                    }
                    vc->like_count += count;
                    std::unordered_map<std::string, std::string> count_info;
                    count_info[_key_play_count] = std::to_string(vc->play_count);
                    ;
                    count_info[_key_like_count] = std::to_string(vc->like_count);
                    ;
                    // 6. 启动事务
                    _rtx.hmset(key, count_info.begin(), count_info.end()).exec();
                    // 数据添加到缓存之后 不要忘记 发布延迟同步消息
                    syncCache(vid);
                    return;
                }
            }
            catch (const sw::redis::WatchError &e)
            {
                ERR("updating the data cache error, while watching the key: {}-{}", vid, e.what());
                throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
            }
            catch (const std::exception &e)
            {
                ERR("Update like count to cache failed, reason: {}-{}", vid, e.what());
                throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
            }
        }
    }
    // 3. 从数据库获取视频点赞数
    VideoCount::ptr VideoCountData::getVideoCountFromDB(const std::string &vid)
    {
        try
        {
            VideoCount::ptr count = std::make_shared<VideoCount>();
            using playQuery = odb::query<VideoPlayCount>;
            using likeQuery = odb::query<VideoLikeCount>;

            auto play_res(_mysql.query_one<VideoPlayCount>(playQuery::video_id == vid));
            if (play_res)
                count->play_count = play_res->count;
            auto like_res(_mysql.query_one<VideoLikeCount>(likeQuery::video_id == vid));
            if (like_res)
                count->like_count = like_res->count;

            return count;
        }
        catch (const odb::exception &e)
        {
            ERR("Get video count from DB failed, reason: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
        return nullptr;
    }
    // 4. 从缓存获取视频点赞数
    VideoCount::ptr VideoCountData::getVideoCountFromCache(const std::string &vid)
    {
        try
        {
            // 1. 获取缓存key
            auto key = getCacheKey(vid);
            // 2. 获取缓存数据
            std::unordered_map<std::string, string> count_info;
            _redis.hgetall(key, std::inserter(count_info, count_info.begin()));
            if (count_info.empty())
            {
                return nullptr;
            }
            VideoCount::ptr count = std::make_shared<VideoCount>();
            // 3. 解析数据
            if (count_info.find(_key_play_count) != count_info.end())
            {
                count->play_count = std::stoul(count_info[_key_play_count]);
            }
            if (count_info.find(_key_like_count) != count_info.end())
            {
                count->like_count = std::stoul(count_info[_key_like_count]);
            }
            return count;
        }
        catch (const sw::redis::Error &e)
        {
            ERR("Get video count from cache failed, reason: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
        return nullptr;
    }
    // 5. 添加视频统计缓存
    void VideoCountData::insertVideoCountToCache(const std::string &vid, const VideoCount::ptr &vc)
    {
        try
        {
            auto key = getCacheKey(vid);
            _redis.hset(key, _key_play_count, std::to_string(vc->play_count));
            _redis.hset(key, _key_like_count, std::to_string(vc->like_count));
        }
        catch (const sw::redis::Error &e)
        {
            ERR("Insert video count to cache failed, reason: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    // 7. 删除视频统计缓存
    void VideoCountData::removeVideoCountFromCache(const std::string &vid)
    {

        try
        {
            auto key = getCacheKey(vid);
            _redis.del(key);
        }
        catch (const sw::redis::Error &e)
        {
            ERR("Remove video count from cache failed, reason: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    // 8. 获取视频统计缓存key
    std::string VideoCountData::getCacheKey(const std::string &vid)
    {
        return _cache_prefix + vid;
    }
    // 9. 缓存同步接口
    void VideoCountData::syncCache(const std::string &vid)
    {
        // 这里的缓存同步不是双鞋删除

        // 而是发布删除消息 在一定时间之后 从缓存加载数据 将播放量同步到数据库
        // 但是本质上也只是发送了一条消息 ，具体的操作在回调函数中就已经完成
        auto key = getCacheKey(vid);
        api_message::CacheToDBMsg msg;
        msg.add_video_id(vid);
        //
        _cache_sync->sync(msg);
    }

    void VideoCountData::syncCacheToDB(const std::string &vid,
                                       const std::shared_ptr<odb::database> &mysql,
                                       const std::shared_ptr<sw::redis::Redis> &redis,
                                       const CacheSync::ptr &delete_sync)
    {

        while (true)
        {

            try
            {
                auto rtx = redis->transaction(false, false);
                auto redis_temp = rtx.redis();
                odb::transaction mtx(mysql->begin());
                auto &mysql_temp = mtx.database();
                auto key = getCacheKey(vid);
                // 1. 缓存统计数据监控
                redis_temp.watch(key);
                // 2. 获取缓存中的统计数据
                std::unordered_map<std::string, std::string> video_info;
                // 3. 从数据库获取视频原信息
                redis_temp.hgetall(key, std::inserter(video_info, video_info.begin()));
                // 4. 修改视频源信息中的播放量字段
                if (video_info.empty())
                    return;
                else
                {
                    // 5. 删除缓存中的视频播放量信息
                    VideoCount::ptr count = std::make_shared<VideoCount>();
                    count->play_count = std::stoul(video_info[_key_play_count]);
                    count->like_count = std::stoul(video_info[_key_like_count]);

                    // 再从数据库获取到视频信息
                    using Query = odb::query<Video>;
                    auto video(mysql_temp.query_one<Video>(Query::video_id == vid));
                    if (!video)
                    {
                        ERR("fetch video from databese error while synchronizing the data, reason, {}", vid);
                        throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
                    }

                    video->set_play_count(count->play_count);
                    mysql_temp.update(*video);
                    mtx.commit();

                    // 在这里必须使用事务来删除这个缓存，因为在事务执行期间，
                    // 若缓存发生了修改，只能退出重新再来，这样才算是发挥了监控的作用
                    rtx.del(key).exec();
                    // 6. 发布延迟删除消息 （对缓存中的统计数据进行二次延迟删除）
                    api_message::DeleteCacheMsg del_msg;
                    del_msg.add_key(key);
                    delete_sync->sync(del_msg);
                }
            }
            catch (const sw::redis::WatchError &e)
            {
                ERR("Failed to update video statistics like count in cache, reason: {}-{}", vid, e.what());
            }
            catch (const std::exception &e)
            {
                ERR("Failed to synchronize the play count statistics of videos to the database, reason: {}-{}", vid, e.what());
                return;
            }
        }
    }

}