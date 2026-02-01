
#pragma once
#include <bite_scaffold/odb.h>
#include <bite_scaffold/mq.h>
#include <bite_scaffold/log.h>
#include <bite_scaffold/redis.h>
#include "../common/error.h"
#include "../common/sync.h"
#include "data.h"
#include <data-odb.hxx>

namespace vp_data
{
    using string = std::string;
    class UserData
    {
    public:
        using ptr = std::shared_ptr<UserData>;

        UserData(odb::transaction &mtx, const std::shared_ptr<sw::redis::Redis> &rtx, vp_sync::CacheSync::ptr &sync) : 
        _mysql(mtx.database()), _redis(rtx), _sync(sync) {}
        void insert(const std::string &uid, const std::string &email);
        bool isExist(const std::string &email, const IdentifyType type = vp_data::IdentifyType::NORMAL);
        User::ptr verify(const std::string &username, const std::string &password);
        User::ptr getUser(const std::string &uid);
        std::unordered_map<string, User::ptr> getListById(const std::unordered_set<std::string> &uids);
        // 获取指定的状态及用户信息列表和总量
        StatusIdentifyUserList::ptr getIdentifyUserList(const UserStatus &status, const IdentifyType &identify, int page, int size);
        // 修改头像，同时会返回之前的avatar id
        std::optional<std::string> modifyAvatar(const std::string &uid, const std::string &avatar_id);
        // 修改用户的状态
        void updateStatus(const std::string &uid, const UserStatus &status);
        // 修改用户的备用昵称
        void updateNickname(const string &uid, const string &nickname);
        // 修改密码
        void updatePassword(const std::string &uid, const std::string &password);
        // 判断用户是否为启用状态
        bool isEnabled(const std::string &uid);
        // 判断某一用户是否是某一状态
        bool hasStatus(const std::string &uid, const UserStatus &status);
        // 修改管理员
        void updateAdmin(const string &uid, const string &nickname, const string &remark, const UserStatus &status);
        // 更新用户头像
        std::optional<std::string> updateAvatar(const string &uid, const string &avatar_id);
        // 通过邮箱获取用户管理员信息
        User::ptr getUserByEmail(const string &email);

    private:
        // 1. 向数据库新增信息
        void insertToDB(const string &uid, const string &email);
        User::ptr getUserByTypeFromDB(const string &email, const IdentifyType &identify = vp_data::IdentifyType::NORMAL);
        // 2, 通过用户id从数据库获取数据
        User::ptr getUserByIdFromDB(const string &uid);
        // 3. 通过邮箱从数据库获取数据
        User::ptr getUserByEmailFromDB(const string &email);
        // 4. 通过手机号从数据库获取信息
        User::ptr getUserByPhoneFromDB(const string &phone);
        // 5. 通过昵称从数据库中获取信息
        User::ptr getUserByNicknameFromDB(const string &nickname);
        // 6. 通过备用名从数据库获取信息
        User::ptr getUserByBakNicknameFromDB(const string &bakname);
        // 7， 通过状态身份获取获取用户信息列表
        StatusIdentifyUserList::ptr getIdentifyUserListFromDB(const UserStatus &status, const IdentifyType &identify, int page, int size);
        // 10. 修改数据库的用户信息
        void updateToDB(const User::ptr &user);
        // 11. 像缓存添加用户信息
        void insertToCache(const User::ptr &user);
        // 12. 从缓存中获取用户的信息
        User::ptr getUserFromCache(const string &uid);
        // 13. 从缓存中删除用户信息
        void removeFromCache(const string &uid);
        // 14. 获取缓存 key
        const string getCacheKey(const string &uid);

    private:
        static const size_t _expire_time;
        static const std::string _prefix;
        static const std::string _key_user_id;
        static const std::string _key_nickname;
        static const std::string _key_bak_nickname;
        static const std::string _key_phone;
        static const std::string _key_email;
        static const std::string _key_avatar_id;
        static const std::string _key_status;
        static const std::string _key_remark;
        static const std::string _key_register_time;

        // 操作句柄
        std::shared_ptr<sw::redis::Redis> _redis;
        odb::database &_mysql;
        vp_sync::CacheSync::ptr _sync;
    };
}