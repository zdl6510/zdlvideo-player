#pragma once
/*
    用户身份角色关联信息的操作封装
    1. 新增用户身份角色关联信息 （向数据库进行添加）
    2. 删除用户身份角色关联信息 （向数据库以及缓存进行删除）
    3. 获取用户身份角色关系（优先从缓存获取，未命中就从数据库获取）
    4. 判断用户是否具有某种身份（获取关系信息，进行判断）
    5， 判断用户是否具有某一种指定的角色（获取关系信息，进行判断）
*/
#include "remove_cache.h"
#include <bite_scaffold/odb.h>

#include <bite_scaffold/mq.h>
#include <bite_scaffold/log.h>
#include <bite_scaffold/redis.h>
#include "data.h"
#include "data-odb.hxx"
#include "remove_cache.h"


namespace vp_data{
    class UserIdentifyRoleData{

        public:
        using ptr = std::shared_ptr<UserIdentifyRoleData>;
        UserIdentifyRoleData(odb::database& db, sw::redis::Redis& redis, constRemoveCache::ptr& sync):
            _mysql(db), _redis(redis), _sync(sync) {}
        // 1. 新增用户身份角色关联信息
        bool insert(UserIdentifyRole& uir);
        bool insert(const std::string& uid, IdentifyType itype, RoleType rtype);
        // 2. 删除用户身份角色关联信息
        bool remove(const std::string& uid, IdentifyType itype, RoleType rtype);
        // 3. 获取用户身份角色关系
        std::vector<UserIdentifyRole> list(const std::string& uid);
        // 4. 判断用户是否具有某种身份
        bool hasIdentify(const std::string& uid, IdentifyType itype);
        // 5. 判断用户是否具有某一种指定的角色
        bool hasRole(const std::string& uid, RoleType rtype);

        private:
        // 1. 向数据库添加用户身份和角色关系
        bool insertToDb(UserIdentifyRole& uir, IdentifyType itype, RoleType rtype);
        // 2. 从数据库删除用户身份和角色关系
        bool removeFromDb(const std::string& uid, IdentifyType itype, RoleType rtype);
        // 3. 从数据库获取用户身份和角色关系
        std::vector<UserIdentifyRole> listFromDb(const std::string& uid);
        // 4， 向缓存中添加用户身份和角色关系
        void insertToCache(UserIdentifyRole& uir, const std::vector<UserIdentifyRole>& uirs);
        // 5， 从缓存中获取用户身份和角色关系
        std::vector<UserIdentifyRole> listFromCache(const std::string& uid);
        // 6. 从缓存中删除用户身份和角色关系
        void removeFromCache(const std::string& uid);
        // 7. 获取缓存key
        std::string getCacheKey(const std::string& uid);
        private:

        static const std::string _cache_prefix;
        // 1. 数据库操作句柄
        odb::database& _mysql;
        // 2. 缓存句柄
        sw::redis::Redis& _redis;
        // 3. 缓存同步对象
        RemoveCache::ptr _sync;
    };
}