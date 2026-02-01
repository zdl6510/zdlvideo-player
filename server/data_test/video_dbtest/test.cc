#include <video.h>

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
	{
		odb::transaction t(mysql->begin());
		vp_data::VideoDBData vdd(t);
		// 设置视频源信息
		auto video = vdd.get("video_6");
		if (!video) {
			ERR("find video failed");
			return 0;
		}
		video->set_summary("this is a test summary");
		vdd.set(video);
		t.commit();
	}
	return 0;
}
