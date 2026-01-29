#pragma once
#include <bite_scaffold/odb.h>

#include <bite_scaffold/mq.h>
#include <bite_scaffold/log.h>
#include <bite_scaffold/redis.h>
#include "../common/error.h"
#include "../common/sync.h"
#include "data.h"
#include <data-odb.hxx>
#include <bite_scaffold/util.h>

namespace vp_data
{
    class VideoIdListData
    {

        template <typename T>
        using vector = std::vector<T>;

    public:
        VideoIdListData(odb::transaction &mtx, const std::shared_ptr<sw::redis::Redis> &rtx, vp_sync::CacheSync::ptr cache_sync) :
         _mysql(mtx.database()), _redis(rtx), _cache_sync(cache_sync) {}
        vector<string> getMainPageList(size_t apge, size_t count);
        vector<string> getUserPageList(const string &uid, size_t page, size_t count);
        vector<string> getCatgoryPageList(size_t category, size_t page, size_t count);
        vector<string> getTagPageList(size_t tag, size_t page, size_t count);
        StatusVideoList::ptr getStatusPageList(VideoStatus status, size_t page, size_t count);
        void syncPageListCache(const std::string &vid, const std::string &uid, size_t catorgory_type, const vector<unsigned int> &tag_type);

        void syncMainPageCache(const string &video_id);
        void syncUserPageCache(const string &uid, const string &video_id);
        void syncCatgoryPageCache(size_t catgory_type, const string &video_id);
        void syncTagPageCache(size_t tag_type, const string &video_id);
    private:
        string getMainPageKey();
        string getUserPageKey(const string &uid);
        string getCatgoryPageKey(size_t catgory_type);
        string getTagPageKey(size_t tag_type);
        void syncCache(const string &key); // 删除缓存 并发布缓存删除消息
       

        vector<VideoMainIdList> getMainPageListFromDB(size_t page, size_t count);
        vector<VideoMainIdList> getMainPageListFromDB(const std::unordered_set<string>& has);

        vector<VideoUserPlayList> getUserPageListFromDB(const string &uid);
        vector<VideoCatgoryPlayList> getCatgoryPageListFromDB(size_t catgory_type, size_t page, size_t count);
        vector<VideoCatgoryPlayList> getCatgoryPageListFromDB(size_t catgory_type);
        vector<VideoTagPlayList> getTagPageListFromDB(size_t tag_type, size_t page, size_t count);
        vector<VideoTagPlayList> getTagPageListFromDB(size_t tag_type);
        StatusVideoList::ptr getStatusPageListFromDB(VideoStatus status, size_t page, size_t count);

        void insertMainPageListToCache(vector<VideoMainIdList> &list);
        void insertUserPageListToCache(const string& uid, const vector<VideoUserPlayList> &v);
        void insertCatgoryPageListToCache(size_t catgory_type, const vector<VideoCatgoryPlayList> &v);
        void insertTagPageListToCache(size_t tag_type, const vector<VideoTagPlayList> &v);

        vector<string> getMainPageListFromCache(size_t apge, size_t count);

        vector<string> getUserPageListFromCache(const string &uid, size_t page, size_t count);
        vector<string> getCatgoryPageListFromCache(size_t category, size_t page, size_t count);
        vector<string> getTagPageListFromCache(size_t tag, size_t page, size_t count);

    private:
        static const size_t _cache_list_size;
        static const size_t _expire_time;
        static const std::string _key_main_page_list;
        static const std::string _key_user_page_list_prefix;
        static const std::string _key_catogory_page_list_prefix;
        static const std::string _key_tag_page_list_prefix;
        odb::database &_mysql;
        std::shared_ptr<sw::redis::Redis> _redis;
        vp_sync::CacheSync::ptr _cache_sync;
    };
}