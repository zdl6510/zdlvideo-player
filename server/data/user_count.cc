#include "user_count.h"
#include <bite_scaffold/util.h>
namespace vp_data
{
    const size_t UserCountData::_expire_time = 1800;
    const std::string UserCountData::_prefix = "user_count_";

    // 需要进行数据在缓存级别的存储
    const std::string UserCountData::_play_ckey = "playCount";
    const std::string UserCountData::_like_ckey = "likeCount";
    const std::string UserCountData::_follower_ckey = "followerCount";
    const std::string UserCountData::_followed_ckey = "followedCount";
    const std::string UserCountData::_comment_ckey = "commentCount";
    const std::string UserCountData::_collection_key = "collectionCount";

    UserCount::ptr UserCountData::getCount(const std::string &uid)
    {
        try
        {
            // 1. 从缓存中获取数据
            UserCount::ptr uc = getCountFromCache(uid);
            if (uc)
                return uc;
            // 2. 从数据库中获取数据
            uc = getCountFromDb(uid);
            // 3. 插入缓存
            if (uc)
                insertToCache(uid, uc);
            return uc;
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取用户统计数据失败！{}-{}", uid, e.what());
            throw;
        }
    }

    void UserCountData::updataPlayCount(const std::string &uid, int count)
    {
        try
        {
            updateCountToCache(uid, _play_ckey, count);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("更新用户播放量失败！{}-{}", uid, e.what());
            throw;
        }
    }

    void UserCountData::updataLikeCount(const std::string &uid, int count)
    {
        try
        {
            updateCountToCache(uid, _like_ckey, count);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("更新用户点赞量失败！{}-{}", uid, e.what());
            throw;
        }
    }
    void UserCountData::updataFollowerCount(const std::string &uid, int count)
    {
        try
        {
            updateCountToCache(uid, _follower_ckey, count);
        }
        catch (const vp_error::VPException &e)
        {   
            ERR("更新用户粉丝量失败！{}-{}", uid, e.what());
            throw;
        }
    }
    void UserCountData::updataFollowedCount(const std::string &uid, int count)
    {
        try
        {
            updateCountToCache(uid, _followed_ckey, count);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("更新用户关注量失败！{}-{}", uid, e.what());
            throw;
        }
    }

    UserCount::ptr UserCountData::getCountFromDb(const std::string &uid)
    {
        try
        {
            // 1. 获取粉丝总量
            using FollowerQuery = odb::query<FollowerCount>;
            auto follower_count = _mysql.query_one<FollowerCount>(
                FollowerQuery::followed_uid == uid);

            // 2. 获取关注总量
            using FollowedQuery = odb::query<FollowedCount>;
            auto followed_count = _mysql.query_one<FollowedCount>(
                FollowedQuery::follower_uid == uid);

            // 3. 获取视频播放总量
            using PlayQuery = odb::query<UserVPlayCount>;
            auto vplay_count = _mysql.query_one<UserVPlayCount>(
                PlayQuery::uploader_uid == uid);
            // 4. 获取视频点赞总量
            using LikeQuery = odb::query<UserVLikeCount>;
            auto vlike_count = _mysql.query_one<UserVLikeCount>(
                LikeQuery::Video::uploader_uid == uid);
            // 5. 封装为UserCount对象并返回
            UserCount::ptr uc = std::make_shared<UserCount>();
            if (follower_count)
                uc->follower_count = follower_count->count;
            if (followed_count)
                uc->followed_count = followed_count->count;
            if (vplay_count)
                uc->vplay_count = vplay_count->count;
            if (vlike_count)
                uc->vlike_count = vlike_count->count;
            return uc;
        }
        catch (const std::exception &e)
        {
            ERR("从数据库获取用户统计数据失败！{}-{}", uid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    UserCount::ptr UserCountData::getCountFromCache(const std::string &uid)
    {
        try
        {
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            std::string key = getCacheKey(uid);
            std::unordered_map<std::string, std::string> map;
            redis.hgetall(key, std::inserter(map, map.end()));
            if (map.empty()) return nullptr;
            UserCount::ptr uc = std::make_shared<UserCount>();
            if (map.find(_play_ckey) != map.end())
                uc->vplay_count = std::stoi(map[_play_ckey]);
            if (map.find(_like_ckey) != map.end())
                uc->vlike_count = std::stoi(map[_like_ckey]);
            if (map.find(_follower_ckey) != map.end())
                uc->follower_count = std::stoi(map[_follower_ckey]);
            if (map.find(_followed_ckey) != map.end())
                uc->followed_count = std::stoi(map[_followed_ckey]);
            return uc;
        }
        catch (const std::exception &e)
        {
            ERR("从缓存获取用户统计数据失败！{}-{}", uid, e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    void UserCountData::insertToCache(const std::string &uid, const UserCount::ptr &uc)
    {
        try
        {
            std::unordered_map<std::string, std::string> values;
            values[_play_ckey] = std::to_string(uc->vplay_count);
            values[_like_ckey] = std::to_string(uc->vlike_count);
            values[_follower_ckey] = std::to_string(uc->follower_count);
            values[_followed_ckey] = std::to_string(uc->followed_count);
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.hmset(getCacheKey(uid), values.begin(), values.end());
            redis.expire(getCacheKey(uid), _expire_time + biteutil::Random::number(0, _expire_time));
        }
        catch (const std::exception &e)
        {
            ERR("插入用户统计数据到缓存失败！{}-{}", uid, e.what());
            throw vp_error::VPException (vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    void UserCountData::updateCountToCache(const std::string &uid,
                                           const std::string &ckey, int count)
    {
        // 1. 获取缓存key
        std::string key = getCacheKey(uid);
        // 2. 启动缓存事务，进行key值监控,在进行监控期间，如果key值发生改变，那么就会直接监控失，抛出异常
        // 3. 读取缓存数据
        while (true)
        {
            try
            {
                auto rtx = _redis->transaction(false, false);
                auto redis = rtx.redis();
                redis.watch(key);
                // 如果用户提供的缓存key 不存在就需要进行任何的操作，直接退出
                bool ret = redis.exists(key);
                if (!ret)
                {
                    auto uc = getCountFromDb(uid);
                    if (uc){
                        insertToCache(uid, uc);
                    }
                }
                // 开始更新
                rtx.hincrby(key, ckey, count);
                rtx.exec();
                break;
            }
            catch (const sw::redis::WatchError &e)
            {
                ERR("缓存事务监控失败！{}-{}", uid, e.what());
                continue;
            }
            catch (const std::exception &e)
            {
            }
        }
    }

    std::string UserCountData::getCacheKey(const std::string &uid)
    {
        return _prefix + uid;
    }

}