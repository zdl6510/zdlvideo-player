#include "verify_code.h"

namespace vp_data
{

    const size_t VerifyCodeData::_expire_time = 300; // 5 minutes
    const std::string VerifyCodeData::_prifix = "verify_code_";
    const std::string VerifyCodeData::_key_ssid = "sessionId";
    const std::string VerifyCodeData::_key_cid = "codeId";
    const std::string VerifyCodeData::_key_code = "verifyCode";
    void VerifyCodeData::insert(const std::string &ssid, const std::string &cid, const std::string &code)
    {

        try
        {
            // 1. 组织缓存key
            auto key = getCacheKey(cid);
            // 2. 根基数据对象，组织缓存操作map
            std::unordered_map<std::string, std::string> map;
            // 3. 添加缓存
            map[_key_ssid] = ssid;
            map[_key_code] = code;
            map[_key_cid] = cid;
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.hmset(key, map.begin(), map.end());
            // 4。 设置过期时间
            // todo:: 设置过期时间长一点方便调试
            redis.expire(key, 300); 
        }
        catch (const std::exception &e)
        {
            ERR("添加验证码失败: {}-{}-{}", ssid, cid, e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    void VerifyCodeData::remove(const std::string &cid)
    {
        try
        {
            // 1. 组织缓存key
            auto key = getCacheKey(cid);
            // 2. 删除缓存
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.del(key);
        }
        catch (const std::exception &e)
        {
            ERR("删除验证码失败: {}-{}", cid, e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
    }
    VerifyCode::ptr VerifyCodeData::get(const std::string &cid)
    {
        try
        {
            // 1. 组织缓存key
            auto key = getCacheKey(cid);
            std::unordered_map<std::string, std::string> map;
            auto rtx = _redis->transaction(false, false);
            auto redis = rtx.redis();
            redis.hgetall(key, std::inserter(map, map.end()));
            if (map.empty()) return nullptr;
            VerifyCode:: ptr code = std::make_shared<VerifyCode>();
            code->code_id = map[_key_cid];
            code->code = map[_key_code];
            code->session_id = map[_key_ssid];
            return code;
        }
        catch (const std::exception &e)
        {
            ERR("获取验证码失败: {}-{}", cid, e.what());
            throw vp_error::VPException(vp_error::VpError::REDIS_OP_FAILED);
        }
        return nullptr;
    }
    std::string VerifyCodeData::getCacheKey(const std::string &cid)
    {
        return _prifix + cid;
    }
}