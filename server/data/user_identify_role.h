#pragma once
/*
    用户身份角色关联信息的操作封装
    1. 新增用户身份角色关联信息 （向数据库进行添加）
    2. 删除用户身份角色关联信息 （向数据库以及缓存进行删除）
    3. 获取用户身份角色关系（优先从缓存获取，未命中就从数据库获取）
    4. 判断用户是否具有某种身份（获取关系信息，进行判断）
    5， 判断用户是否具有某一种指定的角色（获取关系信息，进行判断）
*/
#include <bite_scaffold/odb.h>

#include <bite_scaffold/mq.h>
#include <bite_scaffold/log.h>
#include <bite_scaffold/redis.h>
#include "../common/error.h"
#include "../common/sync.h"
#include "data.h"
#include "data-odb.hxx"


namespace vp_data{
    class UserIdentifyRoleData{

        public:
        using ptr = std::shared_ptr<UserIdentifyRoleData>;
        UserIdentifyRoleData(odb::transaction& mtx, const std::shared_ptr<sw::redis::Redis>& rtx, const vp_sync::CacheSync::ptr& sync):
            _mysql(mtx.database()), _redis(rtx), _sync(sync) {}
            UserIdentifyRoleData(odb::transaction& mtx, const std::shared_ptr<sw::redis::Redis>& rtx):
            _mysql(mtx.database()), _redis(rtx), _sync(nullptr) {}
        // 1. 新增用户身份角色关联信息
        void insert(UserIdentifyRole& uir);
        void insert(const std::string& uid, const IdentifyType& itype, const RoleType& rtype);
        // 2. 删除用户身份角色关联信息
        void remove(const std::string& uid, const IdentifyType& itype, const RoleType &rtype = RoleType::UNKONWN);

        // 3. 获取用户身份角色关系
        std::vector<UserIdentifyRole> list(const std::string& uid);
        // 4. 判断用户是否具有某种身份
        bool hasIdentify(const std::string& uid, IdentifyType itype);
        // 5. 判断用户是否具有某一种指定的角色
        bool hasRole(const std::string& uid, RoleType rtype);

        private:
        // 1. 向数据库添加用户身份和角色关系
        void insertToDb(const std::string& uir, const IdentifyType& itype, const RoleType& rtype);
        // 2. 从数据库删除用户身份和角色关系
        void removeFromDb(const std::string& uid, const IdentifyType& itype, const RoleType& rtype);

        void removeFromDb(const std::string& uid, const IdentifyType& itype);
        void removeFromDb(const std::string& uid, const RoleType& rtype);
        // 3. 从数据库获取用户身份和角色关系
        std::vector<UserIdentifyRole> listFromDb(const std::string& uid);
        // 4， 向缓存中添加用户身份和角色关系
        void insertToCache(const std::string &uid, const std::vector<UserIdentifyRole>& uirs);
        // 5， 从缓存中获取用户身份和角色关系
        std::vector<UserIdentifyRole> listFromCache(const std::string& uid);
        // 6. 从缓存中删除用户身份和角色关系
        void removeFromCache(const std::string& uid);
        // 7. 获取缓存key
        std::string getCacheKey(const std::string& uid);
        private:
        static const size_t _expire_time;
        static const std::string _cache_prefix;
        // 1. 数据库操作句柄
        odb::database& _mysql;
        // 2. 缓存句柄
        std::shared_ptr<sw::redis::Redis> _redis;
        // 3. 缓存同步对象
        vp_sync::CacheSync::ptr _sync;
    };
}