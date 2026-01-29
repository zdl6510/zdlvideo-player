
#include "user_identify_role.h"
#include <bite_scaffold/util.h>
namespace vp_data
{
    const size_t UserIdentifyRoleData::_expire_time = 3600;
    const std::string UserIdentifyRoleData::_cache_prefix = "user_identify_role_";
    // 1. 新增用户身份角色关联信息
    void UserIdentifyRoleData::insert(UserIdentifyRole &uir)
    {
        try
        {
            insertToDb(uir.user_id(), uir.identify_type(), uir.role_type());
        }
        catch (vp_error::VPException &e)
        {
            throw e;
        }
    }
    void UserIdentifyRoleData::insert(const std::string &uid, const IdentifyType &itype, const RoleType &rtype)
    {
        try
        {
            insertToDb(uid, itype, rtype);
        }
        catch (vp_error::VPException &e)
        {
            throw e;
        }
    }
    // 2. 删除用户身份角色关联信息
    void UserIdentifyRoleData::remove(const std::string &uid, const IdentifyType &itype, const RoleType &rtype)
    {

        try
        {

            // 2. 删除数据库数据
            if (itype == IdentifyType::UNKONWN)
            {
                removeFromDb(uid, rtype);
            }
            else if (rtype == RoleType::UNKONWN)
            {
                removeFromDb(uid, itype);
            }
            else
            {
                removeFromDb(uid, itype, rtype);
            }
            // 1. 从缓存删除数据
            removeFromCache(uid);
            // 3.进行缓存数据延迟同步移除
            _sync->sync(getCacheKey(uid));
        }
        catch (vp_error::VPException &e)
        {
            throw e;
        }
    }

    // 3. 获取用户身份角色关系
    std::vector<UserIdentifyRole> UserIdentifyRoleData::list(const std::string &uid)
    {
        try
        {
            // 1. 从缓存获取数据
            auto uirs = listFromCache(uid);
            if (!uirs.empty())
            {
                return uirs;
            }
            // 2. 如果未命中，从 databases 中获取
            uirs = listFromDb(uid);

            // 理论上之一步不因该存在
            if (uirs.empty())
            {
                ERR("user identify role not exists");
                return {};
            }
            return uirs;
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
    }
    // 4. 判断用户是否具有某种身份
    bool UserIdentifyRoleData::hasIdentify(const std::string &uid, IdentifyType itype)
    {
        try
        {
            auto uirs = list(uid);
            for (auto &uir : uirs)
            {
                if (uir.identify_type() == itype)
                    return true;
            }
            return false;
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
    }
    // 5. 判断用户是否具有某一种指定的角色
    bool UserIdentifyRoleData::hasRole(const std::string &uid, RoleType rtype)
    {
        try
        {
            auto uirs = list(uid);
            for (auto &uir : uirs)
            {
                if (uir.role_type() == rtype)
                    return true;
            }
            return false;
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
    }

    // 1. 向数据库添加用户身份和角色关系
    void UserIdentifyRoleData::insertToDb(const std::string &uir, const IdentifyType &itype, const RoleType &rtype)
    {
        try
        {
            UserIdentifyRole Uir(uir, itype, rtype);
            _mysql.persist(Uir);
        }
        catch (const std::exception &e)
        {
            WRN(e.what());
            // return false;
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // 2. 从数据库删除用户身份和角色关系
    void UserIdentifyRoleData::removeFromDb(const std::string &uid, const IdentifyType &itype, const RoleType &rtype)
    {
        try
        {

            using Query = odb::query<UserIdentifyRole>;
            _mysql.erase_query<UserIdentifyRole>(
                Query::user_id == uid &&
                Query::identify_type == itype &&
                Query::role_type == rtype);
        }
        catch (const std::exception &e)
        {
            WRN(e.what());
            // return false;
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }

    void UserIdentifyRoleData::removeFromDb(const std::string &uid, const IdentifyType &itype)
    {
        try
        {

            using Query = odb::query<UserIdentifyRole>;
            _mysql.erase_query<UserIdentifyRole>(
                Query::user_id == uid &&
                Query::identify_type == itype);
        }
        catch (const std::exception &e)
        {
            WRN(e.what());
            // return false;
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    void UserIdentifyRoleData::removeFromDb(const std::string &uid, const RoleType &rtype)
    {
        try
        {

            using Query = odb::query<UserIdentifyRole>;
            _mysql.erase_query<UserIdentifyRole>(
                Query::user_id == uid &&
                Query::role_type == rtype);
        }
        catch (const std::exception &e)
        {
            WRN(e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // 3. 从数据库获取用户身份和角色关系
    std::vector<UserIdentifyRole> UserIdentifyRoleData::listFromDb(const std::string &uid)
    {
        try
        {
            using Query = odb::query<UserIdentifyRole>;
            using Result = odb::result<UserIdentifyRole>;

            Result ruirs = _mysql.query<UserIdentifyRole>(Query::user_id == uid);
            std::vector<UserIdentifyRole> uirs;
            for (auto &uir : ruirs)
            {
                uirs.emplace_back(uir);
            }
            return uirs;
        }
        catch (const std::exception &e)
        {
            WRN(e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // 4， 向缓存中添加用户身份和角色关系
    void UserIdentifyRoleData::insertToCache(const std::string &uid, const std::vector<UserIdentifyRole> &uirs)
    {

        try
        {
            // 还是使用事务来进行操作更保险
            // 1.组装缓存key
            std::string cache_key = getCacheKey(uid);
            // 2. 关系信息是hash 因此需要是阵地身份和角色，组成 unordered_map
            std::unordered_map<int, int> uir_map;
            for (auto &uir : uirs)
            {
                uir_map[(int)uir.identify_type()] = (int)uir.role_type();
            }
            
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            // 3. 写入缓存
            redis.hmset(cache_key, uir_map.begin(), uir_map.end());

            // 4. 设置过期时间
            redis.expire(cache_key, _expire_time + biteutil::Random::number(0, 3600));
        }
        catch (const std::exception &e)
        {
            WRN(e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    // 5， 从缓存中获取用户身份和角色关系
    std::vector<UserIdentifyRole> UserIdentifyRoleData::listFromCache(const std::string &uid)
    {

        try
        {
            // 还是使用事务来进行操作更保险
            // 1. 组装缓存key
            std::string cache_key = getCacheKey(uid);
            // 2. 从缓存中获取数据
            std::unordered_map<std::string, std::string> uir_map;
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.hgetall(cache_key, std::inserter(uir_map, uir_map.end()));
            // 3. 组装关系信息
            std::vector<UserIdentifyRole> uirs;
            for (auto &item : uir_map)
            {
                uirs.emplace_back(uid, static_cast<IdentifyType>(std::stoi(item.first)),
                                  static_cast<RoleType>(std::stoi(item.second)));
            }
            return uirs;
        }
        catch (const std::exception &e)
        {
            WRN(e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    // 6. 从缓存中删除用户身份和角色关系
    void UserIdentifyRoleData::removeFromCache(const std::string &uid)
    {
        try
        {
            // 1. 组装缓存key
            std::string cache_key = getCacheKey(uid);
            // 2. 删除缓存
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.del(cache_key);
        }
        catch (const std::exception &e)
        {
            WRN(e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    // 7. 获取缓存key
    std::string UserIdentifyRoleData::getCacheKey(const std::string &uid)
    {
        return _cache_prefix + uid;
    }

}