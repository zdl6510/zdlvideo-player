#include <file.h>


int main(){
    // 1. 实例化database对象
    biteodb::mysql_settings settings{
        .host = "192.168.233.137",
        .passwd = "123456",
        .db = "vptest",
        .connection_pool_size = 5
    };
    auto handler = biteodb::DBFactory::mysql(settings);

    {
        try{
            odb::transaction t(handler->begin());
            auto &db = t.database();
            // 实例化filedata对象
            vp_data::FileData file_handler(db);

            // 测试文件数据的增删查改
            try{
            vp_data::File file("file_id-1", "uploader_uid-1", "path-1", 2048, "mime-1");
            file_handler.insert(file);
            }catch(const std::exception& e){
                std::cerr << e.what() << std::endl;
            }
            // 更新的对象一定是查询到的对象
            auto file_data = file_handler.selectById("file_id-1");
            if (file_data){
                std::cout << "file_id: " << file_data->file_id() << std::endl;
                std::cout << "uploader_uid: " << file_data->uploader_uid() << std::endl;
                std::cout << "path: " << file_data->path() << std::endl;
                std::cout << "mime: " << file_data->mime() << std::endl;
            }
            else{
                std::cout << "file not found" << std::endl;
            }
            file_data->set_uploader_uid("uploader_uid-2");
            file_handler.update(*file_data);

            // 接下来是删除操作
            file_handler.remove("file_id");
            t.commit();
        }catch(const std::exception& e){
            std::cerr << e.what() << std::endl;
        }
    }
    // 2. 实例化 fileData对象
    
    // 3. 测试文件数据的增删查改
 
    // 4. 关闭数据库连接
    return 0;
}