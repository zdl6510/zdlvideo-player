#include "user.h"
#include <bite_scaffold/util.h>
namespace vp_data
{

    void UserData::insert(const std::string &uid, const std::string &email)
    {

        try
        {
            return insertToDB(uid, email);
        }
        catch (const vp_error::VPException &e)
        {
            throw;
        }
    }
    bool UserData::isExist(const std::string &email, const IdentifyType type)
    {
        return getUserByTypeFromDB(email, type) ? true : false;
    }
    User::ptr UserData::verify(const std::string &username, const std::string &password)
    {
        User::ptr user;
        try
        {
            user = getUserByEmailFromDB(username);
            if (user)
            {
                if (*user->password() == password)
                    return user;
            }
            user = getUserByPhoneFromDB(username);
            if (user)
            {
                if (*user->password() == password)
                    return user;
            }
            user = getUserByNicknameFromDB(username);
            if (user)
            {
                if (*user->password() == password)
                    return user;
            }
            user = getUserByBakNicknameFromDB(username);
            if (user)
            {
                if (*user->password() == password)
                    return user;
            }
        }
        catch (const vp_error::VPException &e)
        {
            throw;
        }
        return nullptr;
    }
    User::ptr UserData::getUser(const std::string &uid)
    {

        try
        {
            // 1.优先从缓存获取，否则从数据库获取
            User::ptr user = getUserFromCache(uid);
            if (user)
            {
                return user;
            }
            user = getUserByIdFromDB(uid);
            if (user)
            {
                insertToCache(user);
            }
            return user;
        }
        catch (const vp_error::VPException &e)
        {
            throw;
            return nullptr;
        }
    }

    std::unordered_map<string, User::ptr> UserData::getListById(const std::unordered_set<std::string> &uids)
    {
        try
        {
            std::unordered_map<string, User::ptr> users;
            for (auto &uid : uids)
            {
                User::ptr user = getUser(uid);
                if (user)
                    users.emplace(uid, user);
            }
            return users;
        }
        catch (const vp_error::VPException &e)
        {
            throw;
        }
    }
    // 获取指定的状态及用户信息列表和总量
    StatusIdentifyUserList::ptr UserData::getIdentifyUserList(const UserStatus &status,
                                                              const IdentifyType &identify, int page, int size)
    {
        try
        {
            return getIdentifyUserListFromDB(status, identify, page, size);
        }
        catch (const vp_error::VPException &e)
        {
            throw;
            return nullptr;
        }
    }
    // 修改头像，同时会返回之前的avatar id
    std::optional<std::string> UserData::updateAvatar(const std::string &uid, const std::string &avatar_fid)
    {
        try
        {
            // 1. 从数据库通过用户ID获取用户信息
            User::ptr user = getUserByIdFromDB(uid);
            if (!user)
            {
                ERR("用户信息不存在: {}", uid);
                throw vp_error::VPException(vp_error::VpError::USER_NOT_EXIST);
            }
            // 2. 更新头像信息
            auto old_avatar = user->avatar_id();
            if (old_avatar && *old_avatar == avatar_fid)
                return std::optional<std::string>();
            user->set_avatar_id(avatar_fid);
            updateToDB(user);
            // 4. 进行缓存同步
            _sync->sync(getCacheKey(uid));
            // 5. 返回原来的头像文件ID
            if (old_avatar)
                return *old_avatar;
        }
        catch (const vp_error::VPException &e)
        {
            throw;
        }
        return std::optional<std::string>();
    }
    // 修改用户的状态
    void UserData::updateStatus(const std::string &uid,
                                const UserStatus &status)
    {
        try
        {
            User::ptr user = getUserByIdFromDB(uid);
            if (user)
            {
                user->set_status(status);
                updateToDB(user);
                // 删除缓存，
                // 进行缓存的二次延迟删除
                _sync->sync(getCacheKey(uid));
                return;
            }
            ERR("用户信息不存在{}", uid);
            throw vp_error::VPException(vp_error::VpError::USER_NOT_EXIST);
        }
        catch (const vp_error::VPException &e)
        {
            throw;
        }
    }
    // 修改用户的昵称
    void UserData::updateNickname(const string &uid, const string &nickname)
    {
        try
        {
            User::ptr user = getUserByIdFromDB(uid);
            if (user)
            {
                user->set_nickname(nickname);
                updateToDB(user);
                // 删除缓存，
                // 进行缓存的二次延迟删除
                _sync->sync(getCacheKey(uid));
                return;
            }
            ERR("用户信息不存在{}", uid);
            throw vp_error::VPException(vp_error::VpError::USER_NOT_EXIST);
        }
        catch (const vp_error::VPException &e)
        {
            throw;
        }
    }
    // 修改密码
    void UserData::updatePassword(const std::string &uid,
                                  const std::string &password)
    {
        try
        {
            User::ptr user = getUserByIdFromDB(uid);
            if (user)
            {
                user->set_password(password);
                updateToDB(user);
                return;
                // 因为缓存中没有保存用户的密码，所以不需要进行
            }
            ERR("用户信息不存在{}", uid);
            throw vp_error::VPException(vp_error::VpError::USER_NOT_EXIST);
        }
        catch (const vp_error::VPException &e)
        {
            throw;
        }
    }
    // 判断用户是否为启用状态
    bool UserData::isEnabled(const std::string &uid)
    {
        return hasStatus(uid, UserStatus::ENABLED);
    }
    // 判断某一用户是否是某一状态
    bool UserData::hasStatus(const std::string &uid, const UserStatus &status)
    {
        try
        {
            User::ptr user = getUser(uid);
            if (user)
            {
                return user->status() == status;
            }
            throw vp_error::VPException(vp_error::VpError::USER_NOT_EXIST);
        }
        catch (const vp_error::VPException &e)
        {
            throw;
            return false;
        }
    }
    // 修改管理员
    void UserData::updateAdmin(const string &uid,
                               const string &nickname,
                               const string &remark, const UserStatus &status)
    {
        try
        {
            // 1. 从数据库获取用户信息
            auto user = getUserByIdFromDB(uid);
            if (!user)
            {
                ERR("用户信息不存在{}", uid);
                throw vp_error::VPException(vp_error::VpError::USER_NOT_EXIST);
            }
            // 2. 更新用户信息 (对于管理员来说，他们的昵称就是我们用户的备用名)
            user->set_bakname(nickname);
            user->set_remark(remark);
            user->set_status(status);
            // 2.1 更新数据库
            updateToDB(user);
            // 2.3 进行缓存的二次延迟删除
            _sync->sync(getCacheKey(uid));
        }
        catch (const vp_error::VPException &e)
        {
            throw;
        }
    }
    // 通过邮箱获取用户管理员信息
    User::ptr UserData::getUserByEmail(const string &email)
    {
        try
        {
            auto user = getUserByEmailFromDB(email);
            if (!user)
            {
                ERR("用户信息不存在{}", email);
                throw vp_error::VPException(vp_error::VpError::USER_NOT_EXIST);
            }
            return user;
        }
        catch (const vp_error::VPException &e)
        {
            throw;
            return nullptr;
        }
    }

    // 1. 向数据库新增信息
    void UserData::insertToDB(const string &uid, const string &email)
    {

        try
        {
            User user(uid, email);
            _mysql.persist(user);
        }
        catch (const odb::exception &e)
        {
            ERR("向数据库新增用户失败{}", e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // @note 通过邮箱和身份信息在数据库中获取用户信息
    User::ptr UserData::getUserByTypeFromDB(const string &email, const IdentifyType &identify)
    {
        try
        {
            using Query = odb::query<EmailIdentifyUser>;
            using Result = odb::result<EmailIdentifyUser>;
            auto res = _mysql.query_one<EmailIdentifyUser>(Query::User::email == email &&
                                                           Query::UserIdentifyRole::identify_type == identify);
            if (res)
            {
                return res->user;
            }
            else
            {
                return nullptr;
            }
        }
        catch (const odb::exception &e)
        {
            ERR("从数据库通过邮箱和身份获取用户信息失败{}-{}", email, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
            return nullptr;
        }
    }
    // 2, 通过用户id从数据库获取数据
    User::ptr UserData::getUserByIdFromDB(const string &uid)
    {
        try
        {
            using Query = odb::query<User>;
            User::ptr user(_mysql.query_one<User>(Query::user_id == uid));
            return user;
        }
        catch (const odb::exception &e)
        {
            ERR("从数据库通过id获取用户信息失败{}-{}", uid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
            return nullptr;
        }
    }
    // 3. 通过邮箱从数据库获取数据
    User::ptr UserData::getUserByEmailFromDB(const string &email)
    {
        try
        {
            using Query = odb::query<User>;
            User::ptr user(_mysql.query_one<User>(Query::email == email));
            return user;
        }
        catch (const odb::exception &e)
        {
            ERR("从数据库通过邮箱获取用户信息失败{}-{}", email, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
            return nullptr;
        }
    }
    // 4. 通过手机号从数据库获取信息
    User::ptr UserData::getUserByPhoneFromDB(const string &phone)
    {
        try
        {
            using Query = odb::query<User>;
            User::ptr user(_mysql.query_one<User>(Query::phone == phone));
            return user;
        }
        catch (const odb::exception &e)
        {
            ERR("从数据库通过手机号获取用户信息失败{}", e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
            return nullptr;
        }
    }
    // 5. 通过昵称从数据库中获取信息
    User::ptr UserData::getUserByNicknameFromDB(const string &nickname)
    {
        try
        {
            using Query = odb::query<User>;
            User::ptr user(_mysql.query_one<User>(Query::nickname == nickname));
            return user;
        }
        catch (const odb::exception &e)
        {
            ERR("从数据库通过昵称获取用户信息失败{}", e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
            return nullptr;
        }
    }
    // 6. 通过备用名从数据库获取信息
    User::ptr UserData::getUserByBakNicknameFromDB(const string &bakname)
    {
        try
        {
            using Query = odb::query<User>;
            User::ptr user(_mysql.query_one<User>(Query::bakname == bakname));
            return user;
        }
        catch (const odb::exception &e)
        {
            ERR("从数据库通过备用名获取用户信息失败{}", e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
            return nullptr;
        }
    }
    // 7， 通过状态身份获取获取用户信息列表
    StatusIdentifyUserList::ptr UserData::getIdentifyUserListFromDB(const UserStatus &status, const IdentifyType &identify, int page, int size)
    {
        try
        {
            // 获取指定身份的用户列表
            StatusIdentifyUserList::ptr list = std::make_shared<StatusIdentifyUserList>();
            auto limit = ASC_LIMIT_PAGE(page, size);
            using Query = odb::query<StatusIdentifyUser>;
            using Result = odb::result<StatusIdentifyUser>;

            Query cond;
            if (status == vp_data::UserStatus::UNKONWN)
            {
                cond = Query(Query::UserIdentifyRole::identify_type == identify);
            }
            else
            {
                cond = Query(Query::User::status == status &&
                                   Query::UserIdentifyRole::identify_type == identify);
            }

            Result result = _mysql.query<StatusIdentifyUser>(cond + limit);
            for (auto &r : result)
            {
                list->list.emplace_back(r);
            }
            // 获取指定身份的用户总量
            using CountQuery = odb::query<StatusIdentifyUser>;
            CountQuery condCount;
             if (status == vp_data::UserStatus::UNKONWN)
            {
                condCount = CountQuery(CountQuery::UserIdentifyRole::identify_type == identify);
            }
            else
            {
                condCount = CountQuery(CountQuery::User::status == status &&
                                              CountQuery::UserIdentifyRole::identify_type == identify);
            }
            // CountQuery condcount = CountQuery(CountQuery::User::status == status &&
            //                                   CountQuery::UserIdentifyRole::identify_type == identify);
            StatusIdentifyUserCount::ptr count(_mysql.query_one<StatusIdentifyUserCount>(condCount));
            if (count)
                list->total = count->count;
            return list;
        }
        catch (const odb::exception &e)
        {
            ERR("从数据库获取指定用户信息列表失败{}-{}-{}", (int)status, (int)identify, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
            return nullptr;
        }
    }
    // 10. 修改数据库的用户信息
    void UserData::updateToDB(const User::ptr &user)
    {
        try
        {
            _mysql.update(*user);
        }
        catch (const odb::exception &e)
        {
            ERR("修改数据库的用户信息失败{}", e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // 11. 像缓存添加用户信息
    void UserData::insertToCache(const User::ptr &user)
    {
        try
        {
            // a. 获取缓存key
            const string &key = getCacheKey(user->user_id());
            // b.组织unordered_map 信息
            std::unordered_map<std::string, std::string> data;
            data[_key_user_id] = user->user_id();
            data[_key_nickname] = user->nickname();
            if (user->bakname())
                data[_key_bak_nickname] = *user->bakname();
            if (user->phone())
                data[_key_phone] = *user->phone();
            data[_key_email] = user->email();
            if (user->avatar_id())
                data[_key_avatar_id] = *user->avatar_id();
            data[_key_status] = std::to_string((int)user->status());
            if (user->remark())
                data[_key_remark] = *user->remark();
            data[_key_register_time] = boost::posix_time::to_simple_string(user->register_time());
            // c. 向缓存中添加数据
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.hmset(key, data.begin(), data.end());
            // d.设置过期时间
            redis.expire(key, _expire_time + biteutil::Random::number(0, _expire_time));
        }
        catch (const std::exception &e)
        {
            ERR("向缓存中添加用户信息失败{}-{}", user->user_id(), e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // 12. 从缓存中获取用户的信息
    User::ptr UserData::getUserFromCache(const string &uid)
    {
        try
        {
            // 1. 获取缓存key
            const string &key = getCacheKey(uid);
            // 2. 从缓存中获取数据
            std::unordered_map<std::string, std::string> data;
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.hgetall(key, std::inserter(data, data.end()));
            if (data.empty())
                return nullptr;
            // 3. 组织用户信息
            User::ptr user = std::make_shared<User>();
            user->set_user_id(data[_key_user_id]);
            user->set_nickname(data[_key_nickname]);
            if (data.find(_key_bak_nickname) != data.end())
                user->set_bakname(data[_key_bak_nickname]);
            if (data.find(_key_phone) != data.end())
                user->set_phone(data[_key_phone]);
            user->set_email(data[_key_email]);
            if (data.find(_key_avatar_id) != data.end())
                user->set_avatar_id(data[_key_avatar_id]);
            user->set_status((UserStatus)std::stoi(data[_key_status]));
            if (data.find(_key_remark) != data.end())
                user->set_remark(data[_key_remark]);
            user->set_register_time(boost::posix_time::time_from_string(data[_key_register_time]));
            return user;
        }
        catch (const std::exception &e)
        {
            ERR("从缓存中获取用户信息失败{}-{}", uid, e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
            return nullptr;
        }
    }
    // 13. 从缓存中删除用户信息
    void UserData::removeFromCache(const string &uid)
    {
        try
        {
            // 1. 获取缓存key
            const string &key = getCacheKey(uid);
            // 2. 从缓存中删除数据
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.del(key);
        }
        catch (const std::exception &e)
        {
            ERR("从缓存中删除用户信息失败{}-{}", uid, e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    // 14. 获取缓存 key
    const string UserData::getCacheKey(const string &uid)
    {

        return _prefix + "_" + uid;
    }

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