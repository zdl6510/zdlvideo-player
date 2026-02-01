#pragma once

#include <follow.h>
#include <permission_role.h>
#include <session.h>
#include <user_count.h>
#include <user_identify_role.h>
#include <user.h>
#include <verify_code.h>
#include <user.pb.h>
#include <base.pb.h>
#include <data-odb.hxx>
#include "svc_sync.h"

namespace svc_user
{
    using namespace vp_data;
    class SvcData
    {
    public:
        using ptr = std::shared_ptr<SvcData>;
        SvcData(std::shared_ptr<sw::redis::Redis> &redis, 
                std::shared_ptr<odb::database> &mysql,
                const vp_sync::CacheSync::ptr &cache_sync);

        // 临时用户登录数据处理， 生成会话id， 像数据库新增临时会话信息
        std::string tempLogin();
        // 会话用户登录： 获取会话信息，返回是否是临时会话
        bool sessionLogin(const std::string &ssid);

        // 返回验证码，添加验证码信息缓存，返回验证id
        void getVCode(const std::string &ssid,  std::string& code_id, std::string& code);
        // 注册或者登录，获取验证码信息进行比对，判断Email是否已经注册 未注册-新增用户身份信息； 已注册-更新会话信息
        void regOrLogin(const std::string &ssid, const std::string &cid, const std::string &code, const std::string &email);
        // 用户名登录 通过用户名过去会话信息 进行密码比对 更新会话
        void normalLogin(const std::string &ssid, const std::string &username, const std::string &password);
        // 退出登录 获取会话信息 跟新会话
        std::string logout(const std::string &ssid);
        // 修改昵称 获取会话信息 更新昵称
        void setNickname(const std::string &ssid, const std::string &nickname);
        // 修改密码 回去会话信息 更新密码
        void setPassword(const std::string &ssid, const std::string &new_password);
        // 修改头像 获取会话信息 更新头像
        std::optional<std::string>  setAvatar(const std::string &ssid, const std::string &avatar);
        // 修改用户状态 获取会话信息 获取目标用户的会话信息 获取目标用户身份信息角色 修改用户状态
        void setStatus(const std::string &ssid, const std::string &uid, vp_data::UserStatus status);
        // 获取用户信息, 获取会话信息 获取目标用户信息
        vp_data::DetailUser::ptr getUser(const std::string &ssid, std::optional<std::string> uid = std::nullopt);
        // 新增关注 获取会话信息 新增关注关系 （判断自己是否已经关注 目关注目标是否是自己）
        void newFollow(const std::string &ssid, const std::string &uid);
        // 取消关注 获取会话信息 取消关注关系 （判断自己是否已经关注 目关注目标是否是自己）
        void delFollow(const std::string &ssid, const std::string &uid);
        // 新增管理员 获取会话信息 获取会话用户目标的信息身份角色 （判断是否为管理员， 是否已经启用 判断目标的管理等级和自己的等级谁高！）
        // 新增管理员身份信息 或者是更新用户身份信息
        void newAdmin(const std::string &ssid, api_message::AdminInfo &info);

        // 编辑管理员信息 （如果更新自己的信息： 不能修改自身的状态）
        void setAdmin(const std::string &ssid, api_message::AdminInfo &info);
        // 删除管理员信息
        void delAdmin(const std::string &ssid, const std::string &uid);

        // 获取管理员列表
        StatusIdentifyUserList::ptr getAdminList(const std::string &ssid, UserStatus status, size_t page, size_t count);
        // 通过邮箱获取管理员 （获取管理员信息，判断是否为管理员 是否启用 目标与自己管理员的等级） 获取管理员信息
        vp_data::StatusIdentifyUser::ptr getAdmin(const std::string &ssid, const std::string &email);
        //

    private:
        const size_t codeLength = 4;
        std::shared_ptr<sw::redis::Redis> _redis;
        std::shared_ptr<odb::database> _mysql;
        vp_sync::CacheSync::ptr _cache_sync;
    };
}