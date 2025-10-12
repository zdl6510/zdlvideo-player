#pragma once
#include <string>
#include <iostream>
#include <memory>
#include <cstddef>
#include <boost/date_time/posix_time/posix_time.hpp>
#include <odb/nullable.hxx>
#include <odb/core.hxx>
namespace vp_data{
#pragma db object table("tbl_session_meta");
class Session{
public:
    using ptr  = std::shared_ptr<Session>;
    Session();
    Session(const std::string& session_id, const std::string& user_id);
    Session (const std::string& session_id);
    // 获取
    size_t id() const; 
    std::string session_id() const; 
    odb::nullable<std::string> user_id() const; 
    // 设置
    void set_id(size_t id);
    void set_session_id(const std::string& session_id);
    void set_user_id(const odb::nullable<std::string>& user_id);

private:
    friend class odb::access;
    #pragma db id auto; // 自增索引
    size_t _id;
    #pragma db unique;
    std::string _session_id;
    #pragma db index;
    odb::nullable<std::string> _user_id;    // 用户Id可能不存在
};
#pragma db object table("tbl_file_meta");
class File{
public:
    using ptr = std::shared_ptr<File>;
    File();
    File(const std::string& file_id, const std::string& uploader_uid, 
        const std::string& path, size_t size, const std::string& mime);
        // 获取
    size_t id() const;
    std::string file_id() const;
    std::string uploader_uid() const;
    std::string path() const;
    size_t size() const;
    std::string mime() const;
        // 设置
    void set_id(size_t id);
    void set_file_id(const std::string& file_id);
    void set_uploader_uid(const std::string& uploader_uid);
    void set_path(const std::string& path);
    void set_size(size_t size);
    void set_mime(const std::string& mime);
private:
    friend class odb::access;
    #pragma db id auto; // 自增索引
    size_t _id;
    #pragma db unique;
    std::string _file_id;
    #pragma db index;
    std::string _uploader_uid;
    std::string _path;
    size_t _size;
    std::string _mime;
};
}

