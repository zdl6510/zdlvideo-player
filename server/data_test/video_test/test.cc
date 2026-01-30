#include <video.h>
// #include <cache_sync.h>
#include <message.pb.h>
int main()
{

    bitelog::bitelog_init();
    // 1. 实例化消息队列客户端对象
    const std::string url = "amqp://admin:123456@192.168.233.137:5672";
    auto mq_client = bitemq::MQFactory::create<bitemq::MQClient>(url);
    // 2. 实例化 数据库操作对象
    biteodb::mysql_settings msettings = {
        .host = "192.168.233.137",
        .passwd = "123456",
        .db = "vptest",
        .connection_pool_size = 5};

    auto mysql = biteodb::DBFactory::mysql(msettings);
    // 3. 实例化缓存对象
    biteredis::redis_settings rsettings = {
        .host = "192.168.233.137",
        .passwd = "123456",
        .connection_pool_size = 3};
    auto redis = biteredis::RedisFactory::create(rsettings);
    // 4. 实例化缓存同步删除对象
    bitemq::declare_settings mqsettings = {
        .exchange = "delete_cache_exchange",
        .exchange_type = "delayed",
        .queue = "delete_cache_queue",
        .delayed_ttl = 3000};

    auto cb = [&](const char *body, size_t len)
    {
        api_message::DeleteCacheMsg msg;
        if (!msg.ParseFromArray(body, len))
        {
            ERR("Parse delete cache message failed");
            return;
        }
        for (int i = 0; i < msg.key_size(); ++i)
        {
            const std::string &key = msg.key(i);
            redis->del(key);
            INF("Delete cache key: {}", key);
        }
    };
    vp_data::CacheSync::ptr sync = std::make_shared<vp_data::CacheSync>(
        mq_client, mqsettings, cb);

    vp_data::Video video;
    video.set_video_id("video_1001");
    video.set_video_fid("file_1001");
    video.set_cover_fid("cover_1001");
    video.set_uploader_uid("user_1001");
    video.set_title("测试视频标题");
    video.set_size(1024000);
    video.set_upload_time(boost::posix_time::second_clock::local_time());
    video.set_duration(300);
    video.set_status(vp_data::VideoStatus::UNKONWN);
    video.set_summary(std::string("这是一个测试视频的简介信息"));
    {
        // // 新增视频源信息
        // odb::transaction mtx(mysql->begin());
        // auto rtx = redis->transaction();
        // vp_data::VideoData v_data(mtx, rtx, sync);
        // v_data.insert(video);
        // mtx.commit();
    }
    {
        // 获取视频大小源信息
        odb::transaction mtx(mysql->begin());
        auto rtx = redis->transaction();

        vp_data::VideoData v_data(mtx, rtx, sync);
        auto vid = "video_1001";
        auto video_ptr = v_data.get(vid);
        if (!video_ptr)
        {
            ERR("video do not exist: {}", vid);
            // return 0;
        }
        else
        {
            DBG("video id: {}", video_ptr->video_id());
            DBG("video fid: {}", video_ptr->video_fid());
            DBG("video title: {}", video_ptr->title());
            if (video_ptr->summary())
                DBG("video summary: {}", *video_ptr->summary());
            DBG("video cover fid: {}", video_ptr->cover_fid());
            DBG("video uploader uid: {}", video_ptr->uploader_uid());
            DBG("video size: {}", video_ptr->size());
            DBG("video upload time: {}", boost::posix_time::to_simple_string(video_ptr->upload_time()));
            DBG("video duration: {}", video_ptr->duration());
            DBG("video status: {}", static_cast<int>(video_ptr->status()));
        }
        mtx.commit();
    }
    {
        // 删除视频源信息
        odb::transaction mtx(mysql->begin());
        auto rtx = redis->transaction();
        vp_data::VideoData v_data(mtx, rtx, sync);
        auto vid = "video_1001";
        v_data.remove(vid);
        mtx.commit();
    }
    {
        // 更新视频源信息
        odb::transaction mtx(mysql->begin());
        auto rtx = redis->transaction();
        vp_data::VideoData v_data(mtx, rtx, sync);
        auto vid = "video_1";
        auto video_ptr = v_data.get(vid);
        if (video_ptr)
        {
            video_ptr->set_title("更新后的视频标题");
            video_ptr->set_size(2048000);
            video_ptr->set_duration(600);
            v_data.update(video_ptr);
        }
        mtx.commit();
    }

    {
        // 根据视频Id获取视频信息
        std::vector<std::string> ids = {std::string("video_1"), "video_2", "video_3", "video_4", "video_5"};

        odb::transaction mtx(mysql->begin());
        auto rtx = redis->transaction();
        vp_data::VideoData v_data(mtx, rtx, sync);
        auto mp = v_data.list(ids);

        for (auto &[x, y] : mp)
        {
            std::cout << "==========================" << std::endl;
            std::cout << "video id: " << y->video_id() << std::endl;
            std::cout << "video fid: " << y->video_fid() << std::endl;
            std::cout << "video title: {}" << y->title() << std::endl;
            if (y->summary())
                DBG("video summary: {}", *y->summary());
            DBG("video cover fid: {}", y->cover_fid());
            DBG("video uploader uid: {}", y->uploader_uid());
            DBG("video size: {}", y->size());
            DBG("video upload time: {}", boost::posix_time::to_simple_string(y->upload_time()));
            DBG("video duration: {}", y->duration());
            DBG("video status: {}", static_cast<int>(y->status()));
            std::cout << "==========================" << std::endl;
        }
    }
    getchar();
    return 0;
}