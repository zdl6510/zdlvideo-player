#include <video_like.h>

int main(){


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
    // 新增视频点赞
    {


        // try{
        //     odb::transaction mtx(mysql->begin());
        //     vp_data::VideoLikeData vl_data(mtx);

        //     vl_data.insert("video_1", "user_id_1");
        //     vl_data.insert("video_1", "user_id_2");
        //     vl_data.insert("video_2", "user_id_2");
        //     vl_data.insert("video_3", "user_id_2");
        //     mtx.commit();
        // }catch(const vp_error::VPException& e){
        //     std::cerr << e.what() <<std::endl;
        // }

        // 现在video_1 的视频源文件被删除,他的点赞信息也会跟着删除
        {
            odb::transaction mtx(mysql->begin());

            vp_data::VideoLikeData vl_data(mtx);
            vl_data.remove("video_1");
            mtx.commit();
        }
    }
    return 0;
}