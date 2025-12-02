#include <barrage.h>
#include <chrono>
#include <iostream>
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

    {
        // 新增弹幕
        odb::transaction mtx(mysql->begin());
        vp_data::Barrage b1("barrage_id_1", "video_1", "user_id_1", "content_1",  3);
        vp_data::Barrage b11("barrage_id_145", "video_1", "user_id_1", "content_1",  32);
        vp_data::Barrage b12("barrage_id_14", "video_1", "user_id_41", "content_54",  30);
        vp_data::Barrage b13("barrage_id_13", "video_1", "user_id_41", "content_51",  36);
        vp_data::Barrage b2("barrage_id_2", "video_2", "user_id_2", "content_2",  4);
        vp_data::Barrage b3("barrage_id_3", "video_3", "user_id_3", "content_3",  140);
        vp_data::Barrage b4("barrage_id_4", "video_4", "user_id_4", "content_4",  110);
        vp_data::Barrage b5("barrage_id_5", "video_5", "user_id_5", "content_5",  10);
        vp_data::BarrageData bd(mtx);
        bd.insert(b1);
        bd.insert(b2);
        bd.insert(b3);
        bd.insert(b4);
        bd.insert(b5);
        bd.insert(b11);
        bd.insert(b12);
        bd.insert(b13);
        mtx.commit();
    }
    {
    // 接下来查询指定video_id的弹幕
    odb::transaction mtx(mysql->begin());
    vp_data::BarrageData bd(mtx);
    auto barrages = bd.list("video_1");
    mtx.commit();
    for (auto& b : barrages){
        std::cout << b->barrage_id() << std::endl;
        std::cout << b->user_id() << std::endl;
        std::cout << b->content() << std::endl;
        std::cout << b->time() << std::endl;
        std::cout << "_-------------------------_" << std::endl;
    }
    }

    return 0;
}