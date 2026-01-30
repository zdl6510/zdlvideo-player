#include <odb/tracer.hxx>
#include "video_idlist.h"
#include <odb/mysql/database.hxx>
#include <odb/transaction.hxx>
#include <message.pb.h>
#include <unordered_set>
#include <iostream>
namespace vp_data
{
    template <typename T>
    using vector = std::vector<T>;

    const size_t VideoIdListData::_expire_time = 600;
    const std::string VideoIdListData::_key_main_page_list = "main_page_list";
    const std::string VideoIdListData::_key_user_page_list_prefix = "user_page_list_";
    const std::string VideoIdListData::_key_catogory_page_list_prefix = "catgory_page_list_";
    const std::string VideoIdListData::_key_tag_page_list_prefix = "tag_page_list_";
    const size_t VideoIdListData::_cache_list_size = 1000;

    vector<string> VideoIdListData::getMainPageList(size_t page, size_t count)
    {
        vector<string> result;

        // 先从缓存获取视频Id
        // 1- 获取的数据量刚好直接返回数据
        result = getMainPageListFromCache(page, count);
        if (!result.empty() && result.size() == count)
            return result;
        // 0- 缓存未命中 获取的数据量不足 -》 从数据获取数据
        if (result.empty() || count < _cache_list_size)
        {
            std::unordered_set<string> has(result.begin(), result.end());
            auto list = getMainPageListFromDB(has); // 1000条数据
            // 缓存未命中 直接组织1000条数据添加缓存
            insertMainPageListToCache(list);
            for (int i = page * count; i < (page + 1) * count && i < list.size(); i++)
            {
                result.emplace_back(list[i].video_id);
            }
        }
        else
        {
            // 不需要添加缓存 直接组织数据返回即可
            auto list = getMainPageListFromDB(page, count); // 获取指定页的数据
            // 组织要返回的Id
            result.clear();
            for (int i = 0; i < count && i < list.size(); i++)
            {
                result.emplace_back(list[i].video_id);
            }
        }
        // 2. 从数据库获取到了 Id 列表 如果未命中就添加缓存

        return result;
    }
    vector<string> VideoIdListData::getUserPageList(const string &uid, size_t page, size_t count)
    {
        vector<string> result;

        // 先从缓存获取视频Id
        // 1- 获取的数据量刚好直接返回数据
        result = getUserPageListFromCache(uid, page, count);
        if (!result.empty())
            return result;
        // 0- 缓存未命中 获取的数据量不足 -》 从数据获取数据

        auto list = getUserPageListFromDB(uid); // 1000条数据
        // 缓存未命中 直接组织1000条数据添加缓存
        insertUserPageListToCache(uid, list);
        for (int i = page * count; i < (page + 1) * count && i < list.size(); i++)
        {
            result.emplace_back(list[i].video_id);
        }

        return result;
    }
    // VideoUserStatusIdList::ptr VideoIdListData::getUserPageList(const std::string &uid, VideoStatus status, size_t page, size_t count) {
    //     VideoUserStatusIdList::ptr result = std::make_shared<VideoUserStatusIdList>();
    //     // 1. 从缓存获取视频ID列表：    获取的时上架视频列表时从缓存获取
    //     result->total = getUserPageListCountFromDB(uid, status);
    //     if (status == VideoStatus::ONLINE) {
    //         result->videos = getUserPageListFromCache(uid, page, count);
    //         //  1-获取到了足量数据；  则直接返回数据
    //         if (result->videos.size() != 0) return result;
    //         //  0- 缓存未命中；2-获取的数据不足量   -》 从数据库获取数据
    //     }
    //     // 2. 从数据库获取视频ID列表： 如果时未命中则添加缓存
    //     auto list = getUserPageListFromDB(uid, status);
    //     //缓存未命中，则获取用户所有数据添加缓存，  缓存中只存放上架状态的视频ID列表
    //     if (status == VideoStatus::ONLINE) insertUserPageListToCache(uid, list);
    //     //组织要返回的ID，需要注意的时list中可能有1000条数据，人家获取的只是其中的区间ID即可
    //     for (int i = page * count; i < (page+1) * count && i < list.size(); i++) {
    //         result->videos.push_back(list[i].video_id);
    //     }
    //     // 3. 返回数据
    //     return result;

    // }
    vector<string> VideoIdListData::getCatgoryPageList(size_t category, size_t page, size_t count)
    {
        vector<string> result;

        // 先从缓存获取视频Id
        // 1- 获取的数据量刚好直接返回数据
        result = getCatgoryPageListFromCache(category, page, count);
        if (!result.empty() && result.size() == count)
            return result;
        // 0- 缓存未命中 获取的数据量不足 -》 从数据获取数据
        if (result.empty() || count < _cache_list_size)
        {
            auto list = getCatgoryPageListFromDB(category); // 1000条数据
            // 缓存未命中 直接组织1000条数据添加缓存
            insertCatgoryPageListToCache(category, list);
            for (int i = page * count; i < (page + 1) * count && i < list.size(); i++)
            {
                result.emplace_back(list[i].video_id);
            }
        }
        else
        {
            // 不需要添加缓存 直接组织数据返回即可
            auto list = getCatgoryPageListFromDB(category, page, count); // 获取指定页的数据
            // 组织要返回的Id
            result.clear();
            for (int i = 0; i < count && i < list.size(); i++)
            {
                result.emplace_back(list[i].video_id);
            }
        }
        // 2. 从数据库获取到了 Id 列表 如果未命中就添加缓存

        return result;
    }
    vector<string> VideoIdListData::getTagPageList(size_t tag, size_t page, size_t count)
    {
        vector<string> result;

        // 先从缓存获取视频Id
        // 1- 获取的数据量刚好直接返回数据
        result = getTagPageListFromCache(tag, page, count);
        if (!result.empty() && result.size() == count)
            return result;
        // 0- 缓存未命中 获取的数据量不足 -》 从数据获取数据
        if (result.empty() && count < _cache_list_size)
        {
            auto list = getTagPageListFromDB(tag); // 1000条数据
            // 缓存未命中 直接组织1000条数据添加缓存
            insertTagPageListToCache(tag, list);
            for (int i = page * count; i < (page + 1) * count && i < list.size(); i++)
            {
                result.emplace_back(list[i].video_id);
            }
        }
        else
        {
            // 不需要添加缓存 直接组织数据返回即可
            auto list = getTagPageListFromDB(tag, page, count); // 获取指定页的数据
            // 组织要返回的Id
            result.clear();
            for (int i = 0; i < count && i < list.size(); i++)
            {
                result.emplace_back(list[i].video_id);
            }
        }
        // 2. 从数据库获取到了 Id 列表 如果未命中就添加缓存

        return result;
    }
    StatusVideoList::ptr VideoIdListData::getStatusPageList(VideoStatus status, size_t page, size_t count)
    {
        return getStatusPageListFromDB(status, page, count);
    }
    void VideoIdListData::syncPageListCache(const std::string &vid, const std::string &uid, size_t catorgory_type, const vector<unsigned int> &tag_type)
    {
        syncMainPageCache(vid);
        syncUserPageCache(uid, vid);
        syncCatgoryPageCache(catorgory_type, vid);
        for (auto tag : tag_type)
            syncTagPageCache(tag, vid);
    }

    string VideoIdListData::getMainPageKey() { return _key_main_page_list; }
    string VideoIdListData::getUserPageKey(const string &uid) { return _key_user_page_list_prefix + uid; }
    string VideoIdListData::getCatgoryPageKey(size_t catgory_type) { return _key_catogory_page_list_prefix + std::to_string(catgory_type); }
    string VideoIdListData::getTagPageKey(size_t tag_type) { return _key_tag_page_list_prefix + std::to_string(tag_type); }
    void VideoIdListData::syncCache(const string &key) // 删除缓存 并发布缓存删除消息
    {
        try
        {
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.del(key);
            _cache_sync->sync(key);
        }
        catch (const sw::redis::Error &e)
        {
            ERR("delete cache error: {}-{}", key, e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    void VideoIdListData::syncMainPageCache(const string &video_id)
    {
        // 1. 获取缓存key
        auto key = getMainPageKey();
        // 2. 判断视频Id 是否存在当前的视频缓存中 若在则需要先删除缓存再删除后返回
        auto rtx = _redis->transaction(false, false);
        auto redis = rtx.redis();
        auto score = redis.zscore(key, video_id);
        if (score)
            return syncCache(key);

        // 3. 从缓存获取数据量 判断是否小于 1000 如果小于需要同步删除缓存后返回
        auto size = redis.zcard(key);
        if (size < _cache_list_size)
            return syncCache(key);
    }
    void VideoIdListData::syncUserPageCache(const string &uid, const string &video_id)
    {
        // 1. 获取缓存key
        auto key = getUserPageKey(uid);
        auto rtx = _redis->transaction(false, false);
        auto redis = rtx.redis();
        // 2. 判断视频Id 是否存在当前的视频缓存中 若在则需要先删除缓存再删除后返回
        auto score = redis.zscore(key, video_id);
        if (score)
            return syncCache(key);

        // 3. 从缓存获取数据量 判断是否小于 1000 如果小于需要同步删除缓存后返回
        auto size = redis.zcard(key);
        if (size < _cache_list_size)
            return syncCache(key);
    }
    void VideoIdListData::syncCatgoryPageCache(size_t catgory_type, const string &video_id)
    {
        // 1. 获取缓存key
        auto key = getCatgoryPageKey(catgory_type);
        // 2. 判断视频Id 是否存在当前的视频缓存中 若在则需要先删除缓存再删除后返回
        auto rtx = _redis->transaction(false, false);
        auto redis = rtx.redis();
        auto score = redis.zscore(key, video_id);
        if (score)
            return syncCache(key);

        // 3. 从缓存获取数据量 判断是否小于 1000 如果小于需要同步删除缓存后返回
        auto size = redis.zcard(key);
        if (size < _cache_list_size)
            return syncCache(key);
    }
    void VideoIdListData::syncTagPageCache(size_t tag_type, const string &video_id)
    {
        // 1. 获取缓存key
        auto key = getTagPageKey(tag_type);
        // 2. 判断视频Id 是否存在当前的视频缓存中 若在则需要先删除缓存再删除后返回
        auto rtx = _redis->transaction(false, false);
        auto redis = rtx.redis();
        auto score = redis.zscore(key, video_id);
        if (score)
            return syncCache(key);

        // 3. 从缓存获取数据量 判断是否小于 1000 如果小于需要同步删除缓存后返回
        auto size = redis.zcard(key);
        if (size < _cache_list_size)
            return syncCache(key);
    }

    vector<VideoMainIdList> VideoIdListData::getMainPageListFromDB(size_t page, size_t count)
    {
        vector<VideoMainIdList> ret;
        try
        {
            using Query = odb::query<VideoMainIdList>;
            Query cond(Query::status == VideoStatus::ONLINE);
            auto limit = DESC_LIMIT_PAGE(page, count); // 获取区间数据
            auto result(_mysql.query<VideoMainIdList>(cond + limit));
            for (auto &i : result)
                ret.emplace_back(i);
            return ret;
        }
        catch (const odb::exception &e)
        {
            ERR("get interval main page list from db error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // 无参数就是直接获取1000条数据
    vector<VideoMainIdList> VideoIdListData::getMainPageListFromDB(const std::unordered_set<string> &has)
    {
        vector<VideoMainIdList> ret;
        try
        {
            using Query = odb::query<VideoMainIdList>;
            Query cond(Query::status == VideoStatus::ONLINE);
            auto limit = DESC_LIMIT_PAGE(0, _cache_list_size);
            auto result(_mysql.query<VideoMainIdList>(cond + limit));
            for (auto &i : result)
            {
                if (has.count(i.video_id))
                    continue;
                ret.emplace_back(i);
            }
            return ret;
        }
        catch (const odb::exception &e)
        {
            ERR("get default main page list from db error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    vector<VideoUserPlayList> VideoIdListData::getUserPageListFromDB(const string &uid)
    {
        vector<VideoUserPlayList> ret;
        try
        {
            using Query = odb::query<VideoUserPlayList>;
            Query cond(Query::status == VideoStatus::ONLINE && Query::uploader_uid == uid);
            auto limit = DESC_LIMIT_PAGE(0, _cache_list_size);
            auto result(_mysql.query<VideoUserPlayList>(cond /*+ limit*/));
            for (auto &i : result)
                ret.emplace_back(i);
            return ret;
        }
        catch (const odb::exception &e)
        {
            ERR("get default user page list from db error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    vector<VideoCatgoryPlayList> VideoIdListData::getCatgoryPageListFromDB(size_t catgory_type, size_t page, size_t count)
    {
        vector<VideoCatgoryPlayList> ret;
        try
        {
            using Query = odb::query<VideoCatgoryPlayList>;
            Query cond(Query::Video::status == VideoStatus::ONLINE && Query::VideoCatgoryTag::catgory_id == catgory_type);
            auto limit = DESC_LIMIT_PAGE(page, count);
            auto result(_mysql.query<VideoCatgoryPlayList>(cond + limit));
            for (auto &i : result)
                ret.emplace_back(i);
            return ret;
        }
        catch (const odb::exception &e)
        {
            ERR("get default Catgory page list from db error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    vector<VideoTagPlayList> VideoIdListData::getTagPageListFromDB(size_t tag_type, size_t page, size_t count)
    {
        vector<VideoTagPlayList> ret;
        try
        {
            using Query = odb::query<VideoTagPlayList>;
            Query cond(Query::Video::status == VideoStatus::ONLINE && Query::VideoCatgoryTag::tag_id == tag_type);
            auto limit = DESC_LIMIT_PAGE(page, count);
            auto result(_mysql.query<VideoTagPlayList>(cond + limit));
            for (auto &i : result)
                ret.emplace_back(i);
            return ret;
        }
        catch (const odb::exception &e)
        {
            ERR("get default Tag page list from db error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    StatusVideoList::ptr VideoIdListData::getStatusPageListFromDB(VideoStatus status, size_t page, size_t count)
    {

        StatusVideoList::ptr ret;
        try
        {
            // 获取状态视频信息列表
            using Query = odb::query<VideoStatusIdList>;
            Query cond;
            //   std::cout << "查询条件: " << cond << std::endl;
            if (status != VideoStatus::UNKONWN)
            {
                cond = Query(Query::status == status);
            }
            

            size_t total = _mysql.query<VideoStatusIdList>(cond).size();
            // std::cout << "总记录数: " << total << std::endl;
            // std::cout << "当前页: " << page << ", 每页: " << count
            //           << ", OFFSET: " << (page * count) << std::endl;
            //   std::cout << cond << std::endl;
            auto limit = ASC_LIMIT_PAGE(page, count);
            odb::result<VideoStatusIdList> result(_mysql.query<VideoStatusIdList>(cond + limit));

            // 获取指定状态是怕视频的数量
            using countQuery = odb::query<VideoStatusIdList>;
            VideoStatusCount::ptr count_result(_mysql.query_one<VideoStatusCount>(cond));

            ret = std::make_shared<StatusVideoList>();
            ret->total = count_result->count;
            for (auto &r : result)
            {
                ret->videos.emplace_back(r.video);
            }
            return ret;
        }
        catch (const odb::exception &e)
        {
            ERR("get default Tag page list from db error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    vector<VideoCatgoryPlayList> VideoIdListData::getCatgoryPageListFromDB(size_t catgory_type)
    {
        return getCatgoryPageListFromDB(catgory_type, 0, _cache_list_size);
    }
    vector<VideoTagPlayList> VideoIdListData::getTagPageListFromDB(size_t tag_type)
    {
        return getTagPageListFromDB(tag_type, 0, _cache_list_size);
    }

    void VideoIdListData::insertMainPageListToCache(vector<VideoMainIdList> &list)
    {
        try
        {
            auto key = getMainPageKey();
            // 2. 组织数据
            std::unordered_map<string, double> video_info;
            for (auto &l : list)
            {
                video_info[l.video_id] = static_cast<size_t>(
                    boost::posix_time::to_time_t(l.order_field));
            }

            // 添加缓存
            if (video_info.size())
            {
                auto rtx = _redis->transaction(false, false);
                auto redis = rtx.redis();
                redis.zadd(key, video_info.begin(), video_info.end());
                // 添加缓存过期时间
                // auto key_ = biteutil::Random::code();
                redis.expire(key, _expire_time + biteutil::Random::number(0, _expire_time));
            }
        }
        catch (const sw::redis::Error &e)
        {
            ERR("insert main page list to cache error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    void VideoIdListData::insertUserPageListToCache(const string &uid, const vector<VideoUserPlayList> &v)
    {
        try
        {
            auto key = getUserPageKey(uid);
            // 2. 组织数据
            std::unordered_map<string, double> video_info;
            for (auto &l : v)
            {
                video_info[l.video_id] = static_cast<size_t>(l.order_field);
            }

            // 添加缓存
            if (video_info.size())
            {
                auto rtx = _redis->transaction(false, false);
                auto redis = rtx.redis();
                
                redis.zadd(key, video_info.begin(), video_info.end());
                // 添加缓存过期时间
                // auto key_ = biteutil::Random::code();
                redis.expire(key, _expire_time + biteutil::Random::number(0, _expire_time));
            }
        }
        catch (const sw::redis::Error &e)
        {
            ERR("insert user page list to cache error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }

    void VideoIdListData::insertCatgoryPageListToCache(size_t catgory_type, const vector<VideoCatgoryPlayList> &v)
    {
        try
        {
            auto key = getCatgoryPageKey(catgory_type);
            // 2. 组织数据
            std::unordered_map<string, double> video_info;
            for (auto &l : v)
            {
                video_info[l.video_id] = static_cast<size_t>(l.order_field);
            }

            // 添加缓存
            if (video_info.size())
            {
                auto rtx = _redis->transaction(false, false);
                auto redis = rtx.redis();
                redis.zadd(key, video_info.begin(), video_info.end());
                // 添加缓存过期时间
                // auto key_ = biteutil::Random::code();
                redis.expire(key, _expire_time + biteutil::Random::number(0, _expire_time));
            }
        }
        catch (const sw::redis::Error &e)
        {
            ERR("insert Catgory page list to cache error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    void VideoIdListData::insertTagPageListToCache(size_t tag_type, const vector<VideoTagPlayList> &v)
    {
        try
        {
            auto key = getTagPageKey(tag_type);
            // 2. 组织数据
            std::unordered_map<string, double> video_info;
            for (auto &l : v)
            {
                video_info[l.video_id] = static_cast<size_t>(l.order_field);
            }
            if (video_info.size())
            {
                auto rtx = _redis->transaction(false, false);
                auto redis = rtx.redis();
                // 添加缓存
                redis.zadd(key, video_info.begin(), video_info.end());
                // 添加缓存过期时间
                // auto key_ = biteutil::Random::code();
                redis.expire(key, _expire_time + biteutil::Random::number(0, _expire_time));
            }
        }
        catch (const sw::redis::Error &e)
        {
            ERR("insert main Tag list to cache error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }

    vector<string> VideoIdListData::getMainPageListFromCache(size_t page, size_t count)
    {
        vector<string> ret;
        try
        {
            auto key = getMainPageKey();
            // 2 从缓存获取数据 以降序获取
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.zrevrange(key, (page)*count, (page + 1) * count - 1, std::back_inserter(ret));
            return ret;
        }
        catch (const sw::redis::Error &e)
        {
            ERR("get main page list from cache error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    vector<string> VideoIdListData::getUserPageListFromCache(const string &uid, size_t page, size_t count)
    {
        vector<string> ret;
        try
        {
            auto key = getUserPageKey(uid);
            // 2 从缓存获取数据 以降序获取
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.zrevrange(key, (page)*count, (page + 1) * count - 1, std::back_inserter(ret));
            return ret;
        }
        catch (const sw::redis::Error &e)
        {
            ERR("get User page list from cache error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    vector<string> VideoIdListData::getCatgoryPageListFromCache(size_t catgory_type, size_t page, size_t count)
    {
        vector<string> ret;
        try
        {
            auto key = getCatgoryPageKey(catgory_type);
            // 2 从缓存获取数据 以降序获取
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.zrevrange(key, (page)*count, (page + 1) * count - 1, std::back_inserter(ret));
            return ret;
        }
        catch (const sw::redis::Error &e)
        {
            ERR("get Catgory page list from cache error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    vector<string> VideoIdListData::getTagPageListFromCache(size_t tag, size_t page, size_t count)
    {
        vector<string> ret;
        try
        {
            auto key = getCatgoryPageKey(tag);
            // 2 从缓存获取数据 以降序获取
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.zrevrange(key, (page)*count, (page + 1) * count - 1, std::back_inserter(ret));
            return ret;
        }
        catch (const sw::redis::Error &e)
        {
            ERR("get Tag page list from cache error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
}