#include "svc_sync.h"
#include "video_count.h"
#include "video.h"
namespace svc_video
{

    CacheDelete::CacheDelete(const std::shared_ptr<sw::redis::Redis> &redis, const bitemq::MQClient::ptr &client,
                             const bitemq::declare_settings &mqsettings)
        : _redis(redis)
    {
        _publisher = std::make_shared<bitemq::Publisher>(client, mqsettings);
        _subscriber = std::make_shared<bitemq::Subscriber>(client, mqsettings);
        _subscriber->consume([this](const char *body, size_t len)
                             { this->callback(body, len); });
    }
    //  缓存同步接口，传入缓存 key发布时拿出消息
    void CacheDelete::sync(const std::string &key)
    {
        try
        {

            auto rtx = _redis->transaction(false, false);
            auto r = rtx.redis();
            api_message::DeleteCacheMsg msg;
            msg.add_key(key);
            bool ret = _publisher->publish(msg.SerializeAsString());
            if (!ret)
            {
                ERR("发布缓存删除延时消息失败");
                throw vp_error::VPException(vp_error::VpError::MQ_OP_FAILED);
            }
        }
        catch (const vp_error::VPException &e)
        {
            ERR("缓存同步接口异常：{}", e.what());
            throw;
        }
        catch (const std::exception &e)
        {
            ERR("服务器内部错误： {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }

    // 消息订阅回调函数，收到key之后会进行缓存数据删除
    void CacheDelete::callback(const char *body, size_t len)
    {
        // 1. 反序列化消息
        api_message::DeleteCacheMsg msg;
        bool ret = msg.ParseFromArray(body, len);
        if (!ret)
        {
            ERR("收到删除缓存延迟消息，但是反序列化失败！");
            return;
        }
        auto rtx = _redis->transaction(false, false);
        auto r = rtx.redis();
        int sz = msg.key_size();
        for (int i = 0; i < sz; i++)
        {
            std::string key = msg.key(i);
            r.del(key);
            DBG("收到删除缓存延迟消息，删除缓存key: {}", msg.key(i).c_str());
        }
    }

    CacheToDB::CacheToDB(const std::shared_ptr<odb::database> &mysql,
                         const std::shared_ptr<sw::redis::Redis> &redis,
                         const CacheDelete::ptr &delete_cache,
                         const bitemq::MQClient::ptr &client,
                         const bitemq::declare_settings &mqsettings)
        : _redis(redis), _mysql(mysql), _delete_cache(delete_cache)
    {
        _publisher = std::make_shared<bitemq::Publisher>(client, mqsettings);
        _subscriber = std::make_shared<bitemq::Subscriber>(client, mqsettings);
        _subscriber->consume([this](const char *body, size_t len)
                             { this->callback(body, len); });
    }
    void CacheToDB::sync(const std::string &key)
    {

        // 在这里只需要几十发布一条消息同步消息
        api_message::CacheToDBMsg msg;
        msg.add_video_id(key);
        bool ret = _publisher->publish(msg.SerializeAsString());
        ;
        if (!ret)
        {
            throw vp_error::VPException(vp_error::VpError::MQ_OP_FAILED);
        }
    }

    void CacheToDB::callback(const char *body, size_t len)
    {
        using namespace vp_data;

        api_message::CacheToDBMsg msg;
        bool ret = msg.ParseFromArray(body, len);
        if (!ret)
        {
            ERR("收到缓存同步消息，但是反序列化失败！");
            return;
        }
        auto rtx = _redis->transaction(false, false);
        auto redis_temp = rtx.redis();
        odb::transaction mtx(_mysql->begin());
        auto &mysql_temp = mtx.database();
        for (int i = 0; i < msg.video_id_size(); i++)
        {
            std::string vid = msg.video_id(i);
            while (true)
            {
                try
                {

                    auto key = vp_data::VideoCountData::getCacheKey(vid);
                    // 1. 缓存统计数据监控
                    redis_temp.watch(key);
                    // 获取缓存中的视频统计数据
                    std::unordered_map<string, string> count_info;
                    redis_temp.hgetall(key, std::inserter(count_info, count_info.end()));
                    if (count_info.empty())
                    {
                        continue;
                    }
                    VideoCount::ptr count = std::make_shared<VideoCount>();
                    count->play_count = std::stol(count_info[vp_data::VideoCountData::_key_play_count]);
                    count->like_count = std::stol(count_info[vp_data::VideoCountData::_key_like_count]);
                    // 从数据库中获取视频数据
                    vp_data::VideoData vd(mtx, _redis, _delete_cache);
                    auto video = vd.getFromDB(vid);
                    if (video == nullptr) {
                        ERR("要查找的视频信息不存在：{}", vid);
                        break;
                    }
                    // 更新播放量
                    video->set_play_count(count->play_count);
                    // 更新数据库
                    vd.update(video);

                    // 在这里必须使用事务来删除这个缓存，因为在事务执行期间，
                    // 若缓存发生了修改，只能退出重新再来，这样才算是发挥了监控的作用
                    rtx.del(key).exec();
                    // 6. 发布延迟删除消息 （对缓存中的统计数据进行二次延迟删除）
                    _delete_cache->sync(key);
                    mtx.commit();
                    break;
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
}