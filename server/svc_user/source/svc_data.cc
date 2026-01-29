#include "svc_data.h"
#include <bite_scaffold/util.h>

namespace svc_user
{

    using namespace vp_data;
    using string = std::string;
    SvcData::SvcData(std::shared_ptr<sw::redis::Redis> &redis, 
                std::shared_ptr<odb::database>& mysql,
                const vp_sync::CacheSync::ptr &cache_sync): 
                                                        _redis(redis),
                                                        _mysql(mysql),
                                                        _cache_sync(cache_sync) {}

    // 临时用户登录数据处理， 生成会话id， 像数据库新增临时会话信息
    std::string SvcData::tempLogin()
    {
        // 1. 生成会话id
        auto ssid = biteutil::Random::code();
        vp_data::Session ss(ssid);
        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            SessionData sd(mtx, _redis, _cache_sync);
            sd.insert(ss);
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
        return ssid;
    }
    // 会话用户登录： 获取会话信息，返回是否是临时会话
    bool SvcData::sessionLogin(const std::string &ssid)
    {
        auto result = false;
        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            SessionData sd(mtx, _redis, _cache_sync);
            auto ss = sd.selectBySid(ssid);
            mtx.commit();
            if (!ss)
            {
                ERR("没有找到会话信息：{}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            if (ss->user_id())
                return false;
            return true;
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
        return result;
    }
    // 返回验证码，添加验证码信息缓存，返回验证id
    void SvcData::getVCode(const std::string &ssid, std::string &code_id, std::string &code)
    {
        code_id = biteutil::Random::code();
        code = biteutil::Random::code(codeLength);
        try
        {
            // auto _redis = _redis->transaction(false, false);
            VerifyCodeData vcd(_redis);
            vcd.insert(ssid, code_id, code);
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    // 注册或者登录，获取验证码信息进行比对，判断Email是否已经注册 未注册-新增用户身份信息； 已注册-更新会话信息
    void SvcData::regOrLogin(const std::string &ssid, const std::string &cid, const std::string &code, const std::string &email)
    {

        odb::transaction mtx(_mysql->begin());
        // auto _redis = _redis->transaction(false, false);
        VerifyCodeData vcd(_redis);
        // 1.通过验证码id获取验证码信息，验证验证码的一致性，若错误就抛出异常
        auto vc = vcd.get(cid);
        if (!vc || vc->session_id != ssid || vc->code_id != cid || vc->code != code)
        {
            ERR("验证信息错误：{}-{}-{}", cid, ssid, code);
            throw vp_error::VPException(vp_error::VpError::VERIFY_CODE_ERROR);
        }
        UserData ud(mtx, _redis, _cache_sync);
        if (!ud.isExist(email))
        {
            // 新邮箱注册
            // 2. 判断邮箱是否已经注册（未注册则 登录加注册 /已注册就登录）
            auto uid = biteutil::Random::code();
            ud.insert(uid, email);
            UserIdentifyRoleData uird(mtx, _redis, _cache_sync);
            uird.insert(uid, IdentifyType::NORMAL, RoleType::USER_NORMAL);
            SessionData sd(mtx, _redis, _cache_sync);
            Session ss(ssid, uid);
            sd.update(ss);
        }
        else
        {
            // 3. 已注册处理： 获取会话信息 获取会话用户id 删除用户的所有历史会话 新增会话信息
            SessionData sd(mtx, _redis, _cache_sync);
            auto ss = sd.selectBySid(ssid);
            if (!ss)
            {
                ERR("没有找到会话信息：{}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            auto uid = ss->user_id();
            if (uid)
            {
                ERR("当前客户端会话已登录：{}-{}", ssid, uid);
                throw vp_error::VPException(vp_error::VpError::SESSION_ALREADY_LOGIN);
            }

            auto user = ud.getUserByEmail(email);
            if (!user)
            {
                ERR("没有通过邮箱找到用户信息：{}", email);
                throw vp_error::VPException(vp_error::VpError::EMAIL_USER_NOT_EXISTS);
            }
            sd.removeByUid(user->user_id()); // 删除用户历史会话（不支持多段登录）
            ss->set_user_id(user->user_id());
            sd.update(*ss);
        }
        mtx.commit();
    }
    // 用户名登录 通过用户名过去会话信息 进行密码比对 获取用户信息 删除历史会话 更新会话
    void SvcData::normalLogin(const std::string &ssid, const std::string &username, const std::string &password)
    {

        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            UserData ud(mtx, _redis, _cache_sync);
            auto user = ud.verify(username, password);
            if (!user)
            {
                INF("用户验证密码信息失败:{}{}", username, password);
                throw vp_error::VPException(vp_error::VpError::USERNAME_OR_PASSWD_ERROR);
            }
            SessionData sd(mtx, _redis, _cache_sync);
            sd.removeByUid(user->user_id()); // 删除用户历史会话（不支持多段登录）
            Session ss(ssid, user->user_id());
            sd.update(ss);
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    // 退出登录 获取会话信息 跟新会话
    string SvcData::logout(const std::string &ssid)
    {
        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            SessionData sd(mtx, _redis, _cache_sync);
            Session ss(ssid);
            sd.update(ss);
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("logout error: {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
        return ssid;
    }
    // 修改昵称 获取会话信息 更新昵称
    void SvcData::setNickname(const std::string &ssid, const std::string &nickname)
    {
        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            SessionData sd(mtx, _redis, _cache_sync);
            auto ss = sd.selectBySid(ssid);
            if (!ss)
            {
                ERR("会话信息不存在 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            auto uid = ss->user_id();
            if (!uid)
            {
                ERR("会话信息中没有用户信息 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_NOT_LOGIN);
            }
            UserData ud(mtx, _redis, _cache_sync);
            ud.updateNickname(*uid, nickname);
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    // 修改密码 回去会话信息 更新密码
    void SvcData::setPassword(const std::string &ssid, const std::string &new_password)
    {

        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            SessionData sd(mtx, _redis, _cache_sync);
            auto ss = sd.selectBySid(ssid);
            if (!ss)
            {
                ERR("会话信息不存在 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            auto uid = ss->user_id();
            if (!uid)
            {
                ERR("会话信息中没有用户信息 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_NOT_LOGIN);
            }
            UserData ud(mtx, _redis, _cache_sync);
            ud.updatePassword(*uid, new_password);
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    // 修改头像 获取会话信息 更新头像
    std::optional<std::string> SvcData::setAvatar(const std::string &ssid, const std::string &avatar)
    {
        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            SessionData sd(mtx, _redis, _cache_sync);
            auto ss = sd.selectBySid(ssid);
            if (!ss)
            {
                ERR("会话信息不存在 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            auto uid = ss->user_id();
            if (!uid)
            {
                ERR("会话信息中没有用户信息 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_NOT_LOGIN);
            }
            UserData ud(mtx, _redis, _cache_sync);
            auto old_avatar = ud.updateAvatar(*uid, avatar);
            mtx.commit();
            return old_avatar;
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    // 修改用户状态 获取会话信息 获取目标用户的会话信息 获取目标用户身份信息角色 修改用户状态
    void SvcData::setStatus(const std::string &ssid, const std::string &uid, vp_data::UserStatus status)
    {

        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            SessionData sd(mtx, _redis, _cache_sync);
            auto ss = sd.selectBySid(ssid);
            if (!ss)
            {
                ERR("会话信息不存在 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            auto cur_uid = ss->user_id();
            if (!cur_uid)
            {
                ERR("会话信息中没有用户信息 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_NOT_LOGIN);
            }
            UserIdentifyRoleData uird(mtx, _redis, _cache_sync);
            bool ret = uird.hasIdentify(*cur_uid, IdentifyType::ADMIN);
            if (!ret)
            {
                ERR("当前用户权限不足 {}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            UserData ud(mtx, _redis, _cache_sync);
            ret = ud.isEnabled(*cur_uid);
            if (!ret)
            {
                ERR("当前用户处于禁用状态：{}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            // 获取目标用户身份角色信息 -- 用于判断当前会话用户·是否为管理员 而目标用户为超管
            auto dest_uir = uird.list(uid);
            if (uird.hasRole(*cur_uid, RoleType::ADMIN_NORMAL) && uird.hasRole(uid, RoleType::ADMIN_SUPER))
            {
                ERR("普通管理员无法修改信号机管理员的信息：{}-{}-{}", ssid, *cur_uid, uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            if (uid == *cur_uid /*&& !ud.hasStatus(uid, status)*/)
            {
                ERR("自己无法修改自己的信息：{}-{}-{}", ssid, *cur_uid, static_cast<int>(status));
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            ud.updateStatus(uid, status);
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    // 获取用户信息, 获取会话信息 获取目标用户信息
    vp_data::DetailUser::ptr SvcData::getUser(const std::string &ssid, std::optional<std::string> uid)
    {
        DetailUser::ptr du;
        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            SessionData sd(mtx, _redis, _cache_sync);
            auto ss = sd.selectBySid(ssid);
            if (!ss)
            {
                ERR("会话信息不存在 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            auto cur_uid = ss->user_id();
            if (!cur_uid)
            {
                ERR("会话信息中没有用户信息 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_NOT_LOGIN);
            }
            du = std::make_shared<DetailUser>();
            // 获取基础信息
            string dst_uid;
            UserData ud(mtx, _redis, _cache_sync);
            if (uid && (*uid).size())
                dst_uid = *uid;
            else
                dst_uid = *cur_uid;
            du->user = ud.getUser(dst_uid);
            if (!du->user)
            {
                ERR("没有找到用户信息：{}", dst_uid);
                throw vp_error::VPException(vp_error::VpError::USER_NOT_EXIST);
            }
            // 获取用户统计数据
            UserCountData ucd(mtx, _redis);
            du->count = ucd.getCount(dst_uid);
            if (!du->count)
            {
                ERR("没有找到用户统计信息：{}", dst_uid);
                throw vp_error::VPException(vp_error::VpError::USER_COUNT_NOT_EXISTS);
            }
            // 获取用户身份信息
            UserIdentifyRoleData uird(mtx, _redis, _cache_sync);
            du->uirs = uird.list(dst_uid);
            if (!du->uirs.size())
            {
                ERR("没有找到用户身份信息：{}", dst_uid);
                throw vp_error::VPException(vp_error::VpError::USER_IDENTIFY_ROLE_NOT_EXISTS);
            }

            // 如果目标用户id和当前用户id不一样，则获取当前用户是否关注目标用户
            if (dst_uid != *cur_uid)
            {
                FollowData fd(mtx);
                du->isFollowing = fd.is_followed(*cur_uid, dst_uid);
            }
            // 如果用户id
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
        return du;
    }
    // 新增关注 获取会话信息 新增关注关系 （判断自己是否已经关注 关注目标是否是自己）
    void SvcData::newFollow(const std::string &ssid, const std::string &uid)
    {

        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            SessionData sd(mtx, _redis, _cache_sync);
            auto ss = sd.selectBySid(ssid);
            if (!ss)
            {
                ERR("会话信息不存在 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            auto cur_uid = ss->user_id();
            if (!cur_uid)
            {
                ERR("会话信息中没有用户信息 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_NOT_LOGIN);
            }
            FollowData fd(mtx);
            bool ret = fd.is_followed(*cur_uid, uid);

            if (ret)
            {
                ERR("当前用户已经关注了目标用户：{}-{}", *cur_uid, uid);
                throw vp_error::VPException(vp_error::VpError::USER_ALREADY_FOLLOWING);
            }
            fd.insert(*cur_uid, uid);

            // 同时要更新缓存中关注数
            vp_data::UserCountData ucd(mtx, _redis);
            ucd.updataFollowedCount(*cur_uid, 1);
            ucd.updataFollowerCount(uid, 1);
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    // 取消关注 获取会话信息 取消关注关系 （判断自己是否已经关注 目关注目标是否是自己）
    void SvcData::delFollow(const std::string &ssid, const std::string &uid)
    {
        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            SessionData sd(mtx, _redis, _cache_sync);
            auto ss = sd.selectBySid(ssid);
            if (!ss)
            {
                ERR("会话信息不存在 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            auto cur_uid = ss->user_id();
            if (!cur_uid)
            {
                ERR("会话信息中没有用户信息 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_NOT_LOGIN);
            }
            FollowData fd(mtx);
            bool ret = fd.is_followed(*cur_uid, uid);

            if (!ret)
            {
                ERR("当前用户未关注了目标用户：{}-{}", *cur_uid, uid);
                throw vp_error::VPException(vp_error::VpError::USER_NOT_FOLLOWING);
            }
            fd.remove(*cur_uid, uid);
            vp_data::UserCountData ucd(mtx, _redis);
            ucd.updataFollowedCount(*cur_uid, -1);
            ucd.updataFollowerCount(uid, -1);
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    // 新增管理员 获取会话信息 获取会话用户目标的信息身份角色 （判断是否为管理员， 是否已经启用 判断目标的管理等级和自己的等级谁高！）
    // 新增管理员身份信息 或者是更新用户身份信息
    void SvcData::newAdmin(const std::string &ssid, api_message::AdminInfo &info)
    {
        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            SessionData sd(mtx, _redis, _cache_sync);
            auto ss = sd.selectBySid(ssid);
            if (!ss)
            {
                ERR("会话信息不存在 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            auto cur_uid = ss->user_id();
            if (!cur_uid)
            {
                ERR("会话信息中没有用户信息 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_NOT_LOGIN);
            }
            UserIdentifyRoleData uird(mtx, _redis, _cache_sync);
            bool ret = uird.hasIdentify(*cur_uid, IdentifyType::ADMIN);
            if (!ret)
            {
                ERR("当前用户权限不足 {}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            UserData ud(mtx, _redis, _cache_sync);
            ret = ud.isEnabled(*cur_uid);
            if (!ret)
            {
                ERR("当前用户处于禁用状态：{}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            // 获取目标用户身份角色信息 -- 用于判断当前会话用户·是否为管理员 而目标用户为超管

           if (info.roletype() == (int)vp_data::RoleType::ADMIN_SUPER &&
                uird.hasRole(*cur_uid, vp_data::RoleType::ADMIN_NORMAL)) {
                ERR("普管无法新增超管用户信息: {}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }

            //    新增管理员
            // 1. 判断目标用户的邮箱是否已经可用，没有就需要先祖注册普通用户，再新增用户信息
            ret = ud.isExist(info.email());
            if (!ret)
            {
                std::string uid = biteutil::Random::code();
                ud.insert(uid, info.email());
                ud.updateAdmin(uid, info.nickname(), info.usermemo(), static_cast<UserStatus>(info.userstatus()));
                uird.insert(uid, IdentifyType::NORMAL, RoleType::USER_NORMAL);
                uird.insert(uid, IdentifyType::ADMIN, static_cast<RoleType>(info.roletype()));
            }
            else
            {
                auto user = ud.getUserByEmail(info.email());
                if (!user)
                {
                    ERR("新增管理员未找到用户邮箱{}", info.email());
                    throw vp_error::VPException(vp_error::VpError::USER_NOT_EXIST);
                }

                ret = uird.hasIdentify(user->user_id(), vp_data::IdentifyType::ADMIN);
                if (ret){
                    ERR("目标已经是管理员用户，无法新增管理员信息{}-{}", ssid, *cur_uid);
                    throw vp_error::VPException(vp_error::VpError::USER_ALREADY_HAS_ADMIN_IDENTIFY);
                }
                ud.updateAdmin(user->user_id(), info.nickname(), info.usermemo(), static_cast<UserStatus>(info.userstatus()));
                uird.insert(user->user_id(), IdentifyType::ADMIN, static_cast<RoleType>(info.roletype()));
            }
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }

    // 编辑管理员信息 （如果更新自己的信息： 不能修改自身的状态）
    void SvcData::setAdmin(const std::string &ssid, api_message::AdminInfo &info)
    {

        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            SessionData sd(mtx, _redis, _cache_sync);
            auto ss = sd.selectBySid(ssid);
            if (!ss)
            {
                ERR("会话信息不存在 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            auto cur_uid = ss->user_id();
            if (!cur_uid)
            {
                ERR("会话信息中没有用户信息 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_NOT_LOGIN);
            }
            UserIdentifyRoleData uird(mtx, _redis, _cache_sync);
            bool ret = uird.hasIdentify(*cur_uid, IdentifyType::ADMIN);
            if (!ret)
            {
                ERR("当前用户权限不足 {}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            UserData ud(mtx, _redis, _cache_sync);
            ret = ud.isEnabled(*cur_uid);
            if (!ret)
            {
                ERR("当前用户处于禁用状态：{}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            // 获取目标用户身份角色信息 -- 用于判断当前会话用户·是否为管理员 而目标用户为超管
            ret = false;
            // for (auto &ry : info.roletype())
            // {
            // if (ry == api_message::RoleType::ROLE_ADMIN_SUPPER)
            if (uird.hasRole(info.userid(), RoleType::ADMIN_SUPER))
            {
                ret = true;
            }
            if (ret && uird.hasRole(*cur_uid, RoleType::ADMIN_NORMAL))
            {
                ERR("普通管理员无法修改超级管理员信息：{}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            // 编辑管理员信息
            if (info.userid() == *cur_uid && info.userstatus() == static_cast<int>(vp_data::UserStatus::DISABLED))
            {
                ERR("管理员不能禁用自己：{}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            ud.updateAdmin(info.userid(), info.nickname(), info.usermemo(), static_cast<vp_data::UserStatus>(info.userstatus()));
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    // 删除管理员信息
    void SvcData::delAdmin(const std::string &ssid, const std::string &uid)
    {
        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            SessionData sd(mtx, _redis, _cache_sync);
            auto ss = sd.selectBySid(ssid);
            if (!ss)
            {
                ERR("会话信息不存在 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            auto cur_uid = ss->user_id();
            if (!cur_uid)
            {
                ERR("会话信息中没有用户信息 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_NOT_LOGIN);
            }
            UserIdentifyRoleData uird(mtx, _redis, _cache_sync);
            bool ret = uird.hasIdentify(*cur_uid, IdentifyType::ADMIN);
            if (!ret)
            {
                ERR("当前用户权限不足 {}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            UserData ud(mtx, _redis, _cache_sync);
            ret = ud.isEnabled(*cur_uid);
            if (!ret)
            {
                ERR("当前用户处于禁用状态：{}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            // 获取目标用户身份角色信息 -- 用于判断当前会话用户·是否为管理员 而目标用户为超管

            if (uird.hasRole(uid, RoleType::ADMIN_SUPER) && uird.hasRole(*cur_uid, RoleType::ADMIN_NORMAL))
            {
                ERR("普通管理员无法删除超级管理员信息：{}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            uird.remove(uid, IdentifyType::ADMIN);
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    // 获取管理员列表 （获取管理员信息，判断是否为管理员 是否启用 目标与自己管理员的等级） 获取管理员信息
    StatusIdentifyUserList::ptr SvcData::getAdminList(const std::string &ssid, UserStatus status, size_t page, size_t count)
    {
        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            SessionData sd(mtx, _redis, _cache_sync);
            auto ss = sd.selectBySid(ssid);
            if (!ss)
            {
                ERR("会话信息不存在 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            auto cur_uid = ss->user_id();
            if (!cur_uid)
            {
                ERR("会话信息中没有用户信息 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_NOT_LOGIN);
            }
            UserIdentifyRoleData uird(mtx, _redis, _cache_sync);
            bool ret = uird.hasIdentify(*cur_uid, IdentifyType::ADMIN);
            if (!ret)
            {
                ERR("当前用户权限不足 {}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            UserData ud(mtx, _redis, _cache_sync);
            ret = ud.isEnabled(*cur_uid);
            if (!ret)
            {
                ERR("当前用户处于禁用状态：{}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            auto list = ud.getIdentifyUserList(status, IdentifyType::ADMIN, page, count);

            mtx.commit();
            return list;
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }

    vp_data::StatusIdentifyUser::ptr SvcData::getAdmin(const std::string &ssid, const std::string &email)
    {

        try
        {
            odb::transaction mtx(_mysql->begin());
            // auto _redis = _redis->transaction(false, false);
            SessionData sd(mtx, _redis, _cache_sync);
            auto ss = sd.selectBySid(ssid);
            if (!ss)
            {
                ERR("会话信息不存在 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
            }
            auto cur_uid = ss->user_id();
            if (!cur_uid)
            {
                ERR("会话信息中没有用户信息 {}", ssid);
                throw vp_error::VPException(vp_error::VpError::SESSION_NOT_LOGIN);
            }
            UserIdentifyRoleData uird(mtx, _redis, _cache_sync);
            bool ret = uird.hasIdentify(*cur_uid, IdentifyType::ADMIN);
            if (!ret)
            {
                ERR("当前用户权限不足 {}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            UserData ud(mtx, _redis, _cache_sync);
            ret = ud.isEnabled(*cur_uid);
            if (!ret)
            {
                ERR("当前用户处于禁用状态：{}-{}", ssid, *cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            // 获取目标用户身份角色信息 -- 用于判断当前会话用户·是否为管理员 而目标用户为超管
            auto admin = ud.getUserByEmail(email);
            if (admin == nullptr)
            {
                throw vp_error::VpError::USER_NOT_EXIST;
            }
            ret = uird.hasIdentify(admin->user_id(), IdentifyType::ADMIN);
            if (ret == false){
                ERR("所查找的用户没有管理员权限：{}-{}", ssid, email);
                throw vp_error::VPException(vp_error::VpError::USER_ALREADY_HAS_NOT_ADMIN_IDENTIFY);
            }
            auto result = std::make_shared<StatusIdentifyUser>();
            result->user = admin;
            if (uird.hasRole(*cur_uid, vp_data::RoleType::ADMIN_SUPER))
                result->role_type = RoleType::ADMIN_SUPER;
            else
                result->role_type = RoleType::ADMIN_NORMAL;
            mtx.commit();
            return result;
        }
        catch (const vp_error::VPException &e)
        {
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR(e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }

}
