#pragma once
#include <user_identify_role.h>
#include <cache_sync.h>
#include <user_count.h>
#include <barrage.h>
#include <session.h>
#include <video_catgory_tag.h>
#include <video_count.h>
#include <video_idlist.h>
#include <user.h>
#include <video_like.h>
#include <video_search.h>
#include <video.h>
#include <user.pb.h>
#include <base.pb.h>
#include <data-odb.hxx>
#include <message.pb.h>

namespace svc_video
{
    using namespace vp_data;
    class SvcData
    {
    public:
        using ptr = std::shared_ptr<SvcData>;
        SvcData(const std::shared_ptr<sw::redis::Redis> &_redis,
                const std::shared_ptr<odb::database> &_mysql,
                const vp_data::CacheSync::ptr &_cache_to_db_sync,
                const vp_data::CacheSync::ptr &_cache_delete_sync,
                const vp_data::RemoveCache::ptr &del_sync,
                const biteics::ESClient::ptr &_es_client,
                const bitemq::Publisher::ptr &_del_file_publisher,
                const bitemq::Publisher::ptr &_transcode_publisher);
        // 向外提供的接口
        void newVideo(const string &ssid, const api_message::NewVideoInfo &info);
        void delVideo(const string &ssid, const string &vid);
        bool judgeVideo(const string &ssid, const string &vid);
        void likeVideo(const string &ssid, const string &vid);
        void playVideo(const string &ssid, const string &vid);
        void newBarrage(const string &ssid, const api_message::BarrageInfo &info);
        std::vector<api_message::BarrageInfo> getBarrage(const string &ssid, const string &vid);
        std::vector<api_message::VideoInfo> onlineVideo(const string &ssid, const string &vid);

        void checkVideo(const string &ssid, const string &vid, bool result);
        void onLineVideo(const std::string &ssid, const std::string &vid);
        void offLineVideo(const std::string &ssid, const std::string &vid);
        std::vector<api_message::VideoInfo> getUserPageList(const string &ssid, std::optional<string> &uid, const int &page, const int &size);
        std::vector<api_message::VideoInfo> getStatusPageList(VideoStatus status, const int &page, const int &size, size_t& total);
        std::vector<api_message::VideoInfo> getMainPageList(const int &page, const int &size);
        std::vector<api_message::VideoInfo> getCatgoryPageList(int catgory_id, const int &page, const int &size);
        std::vector<api_message::VideoInfo> getTagPageList(size_t tag_id, const int &page, const int &size);
        std::vector<api_message::VideoInfo> getSearchPageList(const string& search_key, const int &page, const int &size);
        static void deleteSync(std::shared_ptr<sw::redis::Redis>&_redis, const char *body, size_t len);
        static void cacheToDBSync( std::shared_ptr<odb::database> _mysql,
        std::shared_ptr<sw::redis::Redis> _redis,
        vp_data::CacheSync::ptr _cache_to_db_sync,
        const char *body, size_t len);
    private:

        string getSessionUser(const string& ssid, odb::transaction& mtx, sw::redis::Transaction& rtx);
        std::vector<api_message::VideoInfo> getDetailVideoList
        (odb::transaction& mtx, sw::redis::Transaction &rtx, const std::vector<string>& vid_list);
    private:
        const int uuid_length = 16;
        std::shared_ptr<sw::redis::Redis> _redis;
        std::shared_ptr<odb::database> _mysql;
        vp_data::CacheSync::ptr _cache_to_db_sync;
        vp_data::CacheSync::ptr _cache_delete_sync;
        vp_data::RemoveCache::ptr _del_sync;
        biteics::ESClient::ptr _es_client;

        bitemq::Publisher::ptr _del_file_publisher;
        bitemq::Publisher::ptr _transcode_publisher;
    };

}