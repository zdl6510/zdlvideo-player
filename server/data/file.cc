#include "file.h"

namespace vp_data{
    FileData::FileData(odb::transaction& mtx) : _db(mtx.database()){}
    void FileData::insert(File &file){
        _db.persist(file);
    }
    // !! 传入的对象必须是 selectById的对象 
    void FileData::update(File&file){
        _db.update(file);
    }
    void FileData::remove(const std::string &file_id){
        using Query = odb::query<File>;
        _db.erase_query<File>(Query::file_id == file_id);
    }
    File::ptr FileData::selectById(const std::string &file_id){
        auto filePtr = _db.query_one<File>(odb::query<File>::file_id == file_id);
        if (filePtr == nullptr) return  nullptr;
        return std::make_shared<File>(*filePtr);
    }
}
