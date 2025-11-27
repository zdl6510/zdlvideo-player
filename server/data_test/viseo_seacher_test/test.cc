#include <video_search.h>

int main(){
    bitelog::bitelog_init();


    const std::string url = "http://elastic:123456@192.168.233.137:9200/";

    std::vector<std::string> urls = {url};
    auto client = std::make_shared<biteics::ESClient>(urls);
    vp_data::VideoSearchData vsd(client);
    {
        // 1. 新增视频信息
        // vsd.insert("video_1", "小狗", "小狗汪汪叫", true);
        // vsd.insert("video_2", "小猫", "小猫喵喵叫", true);
        // vsd.insert("video_3", "小兔子", "小兔子呱呱叫", true);
        // vsd.insert("video_4", "小熊猫", "小熊猫吠吠叫", true);
        // vsd.insert("video_5", "小狐狸", "小狐狸叫喵喵叫", true);   
    }

    {
        // // 2. 搜索视频信息
        auto res = vsd.search("喵喵", 0, 10);
        for (auto& item : res) {
           std::cout << item.c_str() << std::endl;
        }
    }
    {

        // 跟新视频信息
        vsd.update("video_1", "小狗", "小狗汪汪叫", false);
        vsd.update("video_2", "小狗学猫叫", "小狗也喵喵叫", true);
    }
    {
        // 删除视频信息
        // vsd.remove("video_2");
    }
    {
        // 删除所有视频信息
        vsd.removeAll();
    }
    return 0;
}