#include "user.h"

namespace vp_data
{

    void UserData::insert(const std::string &uid, const std::string &email){ }
    bool UserData::isExist(const std::string &email, const IdentifyType type){ }
    bool UserData::verify(const std::string &username, const std::string &password){ }
    User::ptr UserData::getBaseInfo(const std::string &uid){ }
    User::ptr UserData::getUser(const std::string &uid){ }
    std::vector<User::ptr> UserData::getListById(const std::vector<std::string> &uids){ }
    // 获取指定的状态及用户信息列表和总量
    std::vector<User::ptr> UserData::getIdentifyUserList(const UserStatus &status, const IdentifyType &identify, int page, int size){ }
    // 修改头像，同时会返回之前的avatar id
    std::optional<std::string> UserData::modifyAvatar(const std::string &uid, const std::string &avatar_id){ }
    // 修改用户的状态
    void UserData::updateStatus(const std::string &uid, const UserStatus &status){ }
    // 修改用户的备用昵称
    void UserData::updateNickname(const string &uid, const string &nickname){ }
    // 修改密码
    void UserData::updatePassword(const std::string &uid, const std::string &password){ }
    // 判断用户是否为启用状态
    bool UserData::isEnabled(const std::string &uid){ }
    // 修改管理员
    void UserData::updateAdmin(const string &uid, const string &nickname, const string &remark, const UserStatus &status){ }
    // 通过邮箱获取用户管理员信息
    User::ptr UserData::getAdminByEmail(const string &email){ }

    // 1. 向数据库新增信息
    void UserData::insertToDB(const string &uid, const string &email){ 

        try{
        User user(uid, email);
        _mysql.persist(user);
        }catch(const odb::exception& e){
            ERR ("向数据库新增用户失败{}", e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // 2, 通过用户id从数据库获取数据
    User::ptr UserData::getUserByIdFromDB(const string &uid){
        try{
            using Query = odb::query<User>;
            User::ptr user(_mysql.query_one<User>(Query::user_id == uid));
            return user;
        }catch(const odb::exception& e){
            ERR ("从数据库通过id获取用户信息失败{}-{}", uid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
            return nullptr;
        }
     }
    // 3. 通过邮箱从数据库获取数据
    User::ptr UserData::getUserByEmailFromDB(const string &email){ 
        try{
            using Query = odb::query<User>;
            User::ptr user(_mysql.query_one<User>(Query::email == email));
            return user;
        }catch(const odb::exception& e){
            ERR ("从数据库通过邮箱获取用户信息失败{}-{}", email, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
            return nullptr;
        }
    }
    // 4. 通过手机号从数据库获取信息
    User::ptr UserData::getUserByPhoneFromDB(const string &phone){ 
        try{
            using Query = odb::query<User>;
            User::ptr user(_mysql.query_one<User>(Query::phone == phone));
            return user;
        }catch(const odb::exception& e){
            ERR ("从数据库通过手机号获取用户信息失败{}", e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
            return nullptr;
        }
    }
    // 5. 通过昵称从数据库中获取信息
    User::ptr UserData::getUserByNicknameFromDB(const string &nickname){ 
        try{
            using Query = odb::query<User>;
            User::ptr user(_mysql.query_one<User>(Query::nickname == nickname));
            return user;
        }catch(const odb::exception& e){
            ERR ("从数据库通过昵称获取用户信息失败{}", e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
            return nullptr;
        }
    }
    // 6. 通过备用名从数据库获取信息
    User::ptr UserData::getUserByBakNicknameFromDB(const string &bakname){ 
        try{
            using Query = odb::query<User>;
            User::ptr user(_mysql.query_one<User>(Query::bakname == bakname));
            return user;
        }catch(const odb::exception& e){
            ERR ("从数据库通过备用名获取用户信息失败{}", e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
            return nullptr;
        }
    }
    // 7， 通过状态身份获取获取用户信息列表
    StatusIdentifyUser::ptr UserData::getIdentifyUserListFromDB(const UserStatus &status, const IdentifyType &identify, int page, int size){ 
        
    }
    // 10. 修改数据库的用户信息
    void UserData::updateToDB(const string &uid, const string &nickname, const string &bakname,
                              const string &phone, const string &email, const string &avatar_id, const string &status, const string &remark){ }
    // 11. 像缓存添加用户信息
    void UserData::insertToCache(const string &uid, const string &nickname, const string &bakname,
                                 const string &phone, const string &email, const string &avatar_id, const string &status, const string &remark){ }
    // 12. 从缓存中获取用户的信息
    User::ptr UserData::getUserFromCache(const string &uid){ }
    // 13. 从缓存中删除用户信息
    void UserData::removeFromCache(const string &uid){ }
    // 14. 获取缓存 key
    const string &UserData::getCacheKey(const string &uid){ }

    const size_t UserData::_expire_time = 3600;
    const std::string UserData::_prefix = "key_user";
    const std::string UserData::_key_user_id = "userId";
    const std::string UserData::_key_nickname = "nickname";
    const std::string UserData::_key_bak_nickname = "bakname";
    const std::string UserData::_key_phone = "phone";
    const std::string UserData::_key_email = "email";
    const std::string UserData::_key_avatar_id = "avatarFileId";
    const std::string UserData::_key_status = "userStatus";
    const std::string UserData::_key_remark = "userMemo";
    const std::string UserData::_key_register_time = "userCTime";
}