
#include "svc_data.h"

namespace svc_gateway
{
    SvcData::SvcData(const std::shared_ptr<sw::redis::Redis> &redis,
                     const std::shared_ptr<odb::database> &mysql) : _redis(redis), _mysql(mysql)
    {
    }

    void SvcData::judgePermission(const std::string &session_id, const std::string &url)
    {

        try
        {
            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction();

            // 2. 通过url 获取授权角色信息
            vp_data::PermissionRoleData permission_role_data(mtx, rtx);
            auto roles = permission_role_data.list(url);
            // 打印一下这个roles
            for (auto &role : roles)
            {
                DBG("url: {}, role: {}", url, (int)role);
            }
            // 3. 如果潘倩结果是0， 那么则表示所有身份均可访问，直接return true
            if (roles.count(vp_data::RoleType::UNKONWN))
            {
                return;
            }
            // 1. 通过会话Id 获取用户 Id （可能不存在）
            vp_data::SessionData session_data(mtx, rtx);
            auto ss = session_data.selectBySid(session_id);
            if (!ss)
            {
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            // 4. 通过用户 Id 获取身份角色信息
            std::vector<vp_data::RoleType> user_roles;
            if (!ss->user_id())
            {
                user_roles.push_back(vp_data::RoleType::USER_GUEST);
            }
            else
            {
                vp_data::UserIdentifyRoleData user_identify_role_data(mtx, rtx);
                auto user_identify_roles = user_identify_role_data.list(ss->user_id().get());
                for (auto &user_identify_role : user_identify_roles)
                {
                    user_roles.push_back(user_identify_role.role_type());
                }
            }
            // 5. 判断用户身份角色是否在授权身份中
            // 打印一下这个user_roles
            for (auto &role : user_roles)
            {
                DBG("role : {}", (int)role);
                if (roles.count(role))
                {
                    return;
                }
            }
            WRN("用户权限不足： {}-{}", session_id, url);
            throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
        }
        catch (const vp_error::VPException &e)
        {
            ERR("judgePermission error: {}", e.what());
            throw;
        }
        catch (const std::exception &e)
        {
            ERR("judgePermission error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }

}