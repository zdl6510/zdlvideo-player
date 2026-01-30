#include <video_catgory_tag.h>
#include <cache_sync.h>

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
        // try
        // {
        //     // 先创建mysql事务
        //     odb::transaction mtx(mysql->begin());
        //     vp_data::VideoCatgoryTagData vct_data(mtx);

        //     vct_data.insert("video_1", 1, 1);
        //     vct_data.insert("video_1", 1, 2);
        //     vct_data.insert("video_1", 1, 3);
        //     vct_data.insert("video_1", 1, 4);

        //     mtx.commit();
        // }
        // catch (const vp_error::VPException &e)
        // {
        //     std::cerr << e.what() << std::endl;
        // }
    }
    {

                    // 先创建mysql事务
            odb::transaction mtx(mysql->begin());
            vp_data::VideoCatgoryTagData vct_data(mtx);

            unsigned int cid = 0;
            std::vector<unsigned int> tags;
            vct_data.getCatgoryTags("video_1", cid, tags);
            std::cout << "catgory id: " << cid << std::endl;
            std::cout << "tags: ";
            for (const auto& t : tags){
                std::cout << t << " ";  
            }
            std::cout << std::endl;
            mtx.commit();
    }
    {
        try
        {
            // 先创建mysql事务
            odb::transaction mtx(mysql->begin());
            vp_data::VideoCatgoryTagData vct_data(mtx);

            vct_data.remove("video_1");

            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            std::cerr << e.what() << std::endl;
        }
    }
    return 0;
}