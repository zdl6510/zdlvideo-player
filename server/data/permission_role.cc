

#include "permission_role.h"

namespace vp_data
{
    void PermissionRoleData::insert(const std::string &url,
                                    const RoleType &roles)
    {

        try
        {
            insertToDb(url, roles);
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
    }
    void PermissionRoleData::insert(const std::string &url,
                                    const std::vector<RoleType> &roles)
    {
        try
        {
            for (auto &role : roles)
            {
                insertToDb(url, role);
            }
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
    }
    // 2. 删除权限角色关系
    void PermissionRoleData::remove(const std::string &url)
    {

        try
        {
            // 1. 删除缓存中的数据
            removeFromDb(url);
            // 2. 删除数据库中的数据
            removeFromCache(url);
            // 3. 发布删除消息
            _sync->sync(getCacheKey(url));
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
    }
    // 应用于更新操作时，调整指定关系角色的操作权限
    void PermissionRoleData::remove(const std::string &url, const RoleType &roles)
    {

        try
        {
            removeFromDb(url, roles);
            // 1. 删除缓存中的数据
            removeFromCache(url);            
            // 2. 删除数据库中的数据

            // 3. 发布删除消息
            // if (!_sync->syncCache({getCacheKey(url)}))
            _sync->sync(getCacheKey(url));
            //     throw vp_error::VPException(vp_error::VpError::MQ_OP_FAILED);
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
    }
    // 3. 查询权限角色关系
    std::unordered_set<RoleType> PermissionRoleData::list(const std::string &url)
    {
        // 1. 从缓存中获取数据
        std::unordered_set<RoleType> roles = listFromCache(url);
        // 2. 如果缓存中没有数据，则从数据库中获取数据
        if (roles.empty())
        {
            roles = listFromDb(url);
            // 3. 向缓存中添加数据
            insertToCache(url, roles);
        }
        return roles;
    }

    // 1. 新增权限操作角色
    void PermissionRoleData::insertToDb(const std::string &url, const RoleType &role)
    {
        try
        {
            OperatorRole orole(url, role);
            _mysql.persist(orole);
        }
        catch (const odb::exception &e)
        {
            ERR("想数据库新增权限角色关系失败， {}-{}-{}", url, (int)role, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // 2. 删除权限角色关系
    void PermissionRoleData::removeFromDb(const std::string &url)
    {
        try
        {
            using Query = odb::query<OperatorRole>;
            _mysql.erase_query<OperatorRole>(Query::operator_url == url);
        }
        catch (const odb::exception &e)
        {
            ERR("想数据库删除所有权限角色关系失败， {}-{}", url, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    void PermissionRoleData::removeFromDb(const std::string &url, const RoleType &role)
    {
        try
        {
            using Query = odb::query<OperatorRole>;
            _mysql.erase_query<OperatorRole>(Query::operator_url == url && Query::role_type == role);
        }
        catch (const odb::exception &e)
        {
            ERR("想数据库删除权限角色关系失败， {}-{}-{}", url, (int)role, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    // 3. 查询权限角色关系
    std::unordered_set<RoleType> PermissionRoleData::listFromDb(const std::string &url)
    {
        using Query = odb::query<OperatorRole>;
        using Result = odb::result<OperatorRole>;
        std::unordered_set<RoleType> roles;
        try
        {
            Result result = _mysql.query<OperatorRole>(Query::operator_url == url);
            for (auto &r : result)
            {
                roles.insert(r.role_type());
            }
        }
        catch (const odb::exception &e)
        {
            ERR("从数据库获取权限角色关系失败， {}-{}", url, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
        return roles;
    }
    // 4. 向缓存添加权限角色消息
    void PermissionRoleData::insertToCache(const std::string &url,
                                           const std::unordered_set<RoleType> &roles)
    {
        try
        {
            std::string key = getCacheKey(url);
            for (auto &role : roles)
            {
                auto rtx = _redis->transaction(false, false);
                auto redis = rtx.redis();
                redis.sadd(key, std::to_string((int)role));
            }
        }
        catch (const sw::redis::RedirectionError &e)
        {
            ERR("向缓存添加权限角色消息失败， {}-{}", url, e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    // 5. 从缓存中获取权限角色消息
    std::unordered_set<RoleType> PermissionRoleData::listFromCache(const std::string &url)
    {

        std::unordered_set<std::string> roles;
        std::unordered_set<RoleType> result;
        try
        {
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            std::string key = getCacheKey(url);
            redis.smembers(key, std::inserter(roles, roles.end()));
            for (auto &role : roles)
            {
                result.insert((RoleType)std::stoi(role));
            }
        }
        catch (const sw::redis::RedirectionError &e)
        {
            ERR("从缓存获取权限角色消息失败， {}-{}", url, e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
        return result;
    }
    // 6. 从缓存中删除权限角色消息
    void PermissionRoleData::removeFromCache(const std::string &url)
    {
        try
        {
            std::string key = getCacheKey(url);
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.del(key);
        }
        catch (const sw::redis::RedirectionError &e)
        {
            ERR("从缓存删除权限角色消息失败， {}-{}", url, e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    // 7. 获取缓存key
    std::string PermissionRoleData::getCacheKey(const std::string &url)
    {
        return _prifix + url;
    }
}