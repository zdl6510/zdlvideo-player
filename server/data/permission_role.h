#pragma once

#include <bite_scaffold/odb.h>
#include <bite_scaffold/mq.h>
#include <bite_scaffold/log.h>
#include <bite_scaffold/redis.h>
#include "../common/error.h"
#include "../common/sync.h"
#include "data.h"
#include "data-odb.hxx"


namespace vp_data{
    class PermissionRoleData {
        public:
        using ptr = std::shared_ptr<PermissionRoleData>;
        PermissionRoleData(odb::transaction& mtx, const std::shared_ptr<sw::redis::Redis>& rtx, 
            const vp_sync::CacheSync::ptr& sync) : 
        _mysql(mtx.database()), _redis(rtx), _sync(sync) {}
        PermissionRoleData(odb::transaction& mtx,  const std::shared_ptr<sw::redis::Redis>& rtx) : 
        _mysql(mtx.database()), _redis(rtx), _sync(nullptr) {}
        // 1. 新增权限操作角色
        void insert( const std::string& url, const RoleType& roles);
        void insert( const std::string& url, const std::vector<RoleType>& roles);
        // 2. 删除权限角色关系
        void remove(const std::string& url);
        // 应用于更新操作时，调整指定关系角色的操作权限
        void remove(const std::string& url, const RoleType& roles);
        // 3. 查询权限角色关系
        std::unordered_set<RoleType> list(const std::string& url);

        private:
        // 1. 新增权限操作角色
        void insertToDb(const std::string& url, const RoleType& roles);
        // 2. 删除权限角色关系
        void removeFromDb(const std::string& url);
        void removeFromDb(const std::string& url, const RoleType& roles);
        // 3. 查询权限角色关系
        std::unordered_set<RoleType> listFromDb(const std::string& url);
        // 4. 向缓存添加权限角色消息
        void insertToCache(const std::string& url, const std::unordered_set<RoleType>& roles);
        // 5. 从缓存中获取权限角色消息
        std::unordered_set<RoleType> listFromCache(const std::string& url);
        // 6. 从缓存中删除权限角色消息
        void removeFromCache(const std::string& url);
        // 7. 获取缓存key
        std::string getCacheKey(const std::string& url);

        private:
        const std::string _prifix = "permission_role_";
        // 数据库句柄
        odb::database& _mysql;
        // 缓存操作句柄
        std::shared_ptr<sw::redis::Redis> _redis;
        // 缓存操作对象
        vp_sync::CacheSync::ptr _sync;
    };
}