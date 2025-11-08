#pragma once
#include <string>
#include <iostream>
#include <memory>
#include <cstddef>
#include <boost/date_time/posix_time/posix_time.hpp>
#include <odb/nullable.hxx>
#include <odb/core.hxx>
namespace vp_data
{
#pragma db object table("tbl_session_meta")
    class Session
    {
    public:
        using ptr = std::shared_ptr<Session>;
        Session();
        Session(const std::string &session_id, const std::string &user_id);
        Session(const std::string &session_id);
        // 获取
        size_t id() const;
        std::string session_id() const;
        odb::nullable<std::string> user_id() const;
        // 设置
        void set_id(size_t id);
        void set_session_id(const std::string &session_id);
        void set_user_id(const odb::nullable<std::string> &user_id);

    private:
        friend class odb::access;
#pragma db id auto // 自增索引
        size_t _id;
#pragma db unique type("VARCHAR(64)")
        std::string _session_id;
#pragma db index type("VARCHAR(64)")
        odb::nullable<std::string> _user_id; // 用户Id可能不存在
    };

// 通过view来获取智能指针对象
#pragma db view object(Session) \
    query((?))
    struct SessionPtr
    {
        using ptr = std::shared_ptr<SessionPtr>;
        std::shared_ptr<Session> session;
    };

#pragma db object table("tbl_file_meta")
    class File
    {
    public:
        using ptr = std::shared_ptr<File>;
        File();
        File(const std::string &file_id, const std::string &uploader_uid,
             const std::string &path, size_t size, const std::string &mime);
        // 获取
        size_t id() const;
        std::string file_id() const;
        std::string uploader_uid() const;
        std::string path() const;
        size_t size() const;
        std::string mime() const;
        // 设置
        void set_id(size_t id);
        void set_file_id(const std::string &file_id);
        void set_uploader_uid(const std::string &uploader_uid);
        void set_path(const std::string &path);
        void set_size(size_t size);
        void set_mime(const std::string &mime);

    private:
        friend class odb::access;
#pragma db id auto // 自增索引
        size_t _id;
#pragma db unique type("VARCHAR(64)")
        std::string _file_id;
#pragma db index type("VARCHAR(64)")
        std::string _uploader_uid;
#pragma db type("VARCHAR(64)")
        std::string _path;
        size_t _size;
#pragma db type("VARCHAR(32)")
        std::string _mime;
    };

    enum class IdentifyType
    {
        UNKONWN = 0,
        ADMIN,
        NORMAL,
    };
#pragma db object table("tbl_identify_meta")
    class Identify
    {
    public:
        using ptr = std::shared_ptr<Identify>;
        Identify();
        Identify(const std::string &identify_id, IdentifyType type, const std::string &name);

        size_t id() const;
        std::string identify_id() const;
        IdentifyType type() const;
        std::string name() const;

        void set_id(size_t id);
        void set_identify_id(const std::string &identify_id);
        void set_type(IdentifyType type);
        void set_name(const std::string &name);

    private:
        friend class odb::access;
#pragma db id auto // 自增索引
        size_t _id;
#pragma db index type("VARCHAR(64)")
        std::string _identify_id;
#pragma db type("TINYINT")
        IdentifyType _type;
#pragma db type("VARCHAR(64)")
        std::string _name;
    };

    // 超级管理员, 管理员 登录用户 未登录用户
    enum class RoleType
    {
        UNKONWN = 0,
        SUPER_ADMIN,
        MORMAL_ADMIN,
        USER_LOGIN,
        USER_UNLOGIN
    };
#pragma db object table("tbl_role_meta")
    class Role
    {
    public:
        using ptr = std::shared_ptr<Role>;
        Role();
        Role(const std::string &role_id, RoleType type, const std::string &name);

        size_t id() const;
        std::string role_id() const;
        RoleType type() const;
        std::string name() const;

        void set_id(size_t id);
        void set_role_id(const std::string &role_id);
        void set_type(RoleType type);
        void set_name(const std::string &name);

    private:
        friend class odb::access;
#pragma db id auto // 自增索引
        size_t _id;
#pragma db index type("VARCHAR(64)")
        std::string _role_id;
#pragma db type("TINYINT")
        RoleType _type;
#pragma db type("VARCHAR(64)")
        std::string _name;
    };
}