
#include "user_identify_role.h"

namespace vp_data
{

    const std::string UserIdentifyRoleData::_cache_prefix = "user_identify_role_";
    // 1. 新增用户身份角色关联信息
    bool UserIdentifyRoleData::insert(UserIdentifyRole &uir)
    {
    }
    bool UserIdentifyRoleData::insert(const std::string &uid, IdentifyType itype, RoleType rtype)
    {
    }
    // 2. 删除用户身份角色关联信息
    bool UserIdentifyRoleData::remove(const std::string &uid, IdentifyType itype, RoleType rtype)
    {
    }
    // 3. 获取用户身份角色关系
    std::vector<UserIdentifyRole> UserIdentifyRoleData::list(const std::string &uid)
    {
    }
    // 4. 判断用户是否具有某种身份
    bool UserIdentifyRoleData::hasIdentify(const std::string &uid, IdentifyType itype)
    {
    }
    // 5. 判断用户是否具有某一种指定的角色
    bool UserIdentifyRoleData::hasRole(const std::string &uid, RoleType rtype)
    {
    }

    // 1. 向数据库添加用户身份和角色关系
    bool UserIdentifyRoleData::insertToDb(UserIdentifyRole &uir, IdentifyType itype, RoleType rtype)
    {
        try
        {
            odb::transaction t(_mysql);
            auto mysql = t.database();
            UserIdentifyRole uir(uid, itype, rtype);
            mysql.persist(uir);
            t.commit();
            return true;
        }
        catch (const std::exception &e)
        {
            WRN(e.what());
            return false;
        }
    }
    // 2. 从数据库删除用户身份和角色关系
    bool UserIdentifyRoleData::removeFromDb(const std::string &uid, IdentifyType itype, RoleType rtype)
    {
        try
        {
            odb::transaction t(_mysql);
            auto mysql = t.database();
            mysql.erase_query(
                UserIdentifyRole::user_id == uid &&
                UserIdentifyRole::identify_type == itype &&
                UserIdentifyRole::role_type == rtype);
            t.commit();
            return true;
        }
        catch (const std::exception &e)
        {
            WRN(e.what());
            return false;
        }
    }
    // 3. 从数据库获取用户身份和角色关系
    std::vector<UserIdentifyRole> UserIdentifyRoleData::listFromDb(const std::string &uid)
    {
        try
        {
            odb::transaction t(_mysql);
            auto mysql = t.database();
            using Query = odb::query<UserIdentifyRole> using Result = odb::result<UserIdentifyRole>;

            Result ruirs = mysql.query<UserIdentifyRole>(Query::user_id == uid)
                               std::vector<UserIdentifyRole>
                                   uirs;
            uirs.emplace(ruirs.begin(), ruirs.end())
                t.commit();
            return uirs;
        }
        catch (const std::exception &e)
        {
            WRN(e.what());
            return {};
        }
    }
    // 4， 向缓存中添加用户身份和角色关系
    void UserIdentifyRoleData::insertToCache(UserIdentifyRole &uir, const std::vector<UserIdentifyRole> &uirs)
    {
        // 1.
    }
    // 5， 从缓存中获取用户身份和角色关系
    std::vector<UserIdentifyRole> UserIdentifyRoleData::listFromCache(const std::string &uid)
    {
    }
    // 6. 从缓存中删除用户身份和角色关系
    void UserIdentifyRoleData::removeFromCache(const std::string &uid)
    {
    }
    // 7. 获取缓存key
    std::string UserIdentifyRoleData::getCacheKey(const std::string &uid)
    {
        return _cache_prefix + uid;
    }

}