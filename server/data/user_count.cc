#include "user_count.h"

namespace vp_data
{
    const size_t UserCountData::_expire_time = 1800;
    const std::string UserCountData::_prefix = "user_count_";

    // 需要进行数据在缓存级别的存储
    const std::string UserCountData::_play_ckey = "playCount";
    const std::string UserCountData::_like_ckey = "likeCount";
    const std::string UserCountData::_follower_ckey = "followerCount";
    const std::string UserCountData::_followed_ckey = "followedCount";
    const std::string UserCountData::_comment_ckey = "commentCount";
    const std::string UserCountData::_collection_key = "collectionCount";

    UserCount::ptr UserCountData::getCount(const std::string &uid)
    {
    }
    void UserCountData::updataPlayCount(const std::string &uid, int count)
    {
    }
    void UserCountData::updataLikeCount(const std::string &uid, int count)
    {
    }
    void UserCountData::updataFollowerCount(const std::string &uid, int count)
    {
    }
    void UserCountData::updataFollowedCount(const std::string &uid, int count)
    {
    }

    UserCount::ptr UserCountData::getCountFromDb(const std::string &uid)
    {
        try{

        }catch(const std::exception& e){
            
        }
    }
    UserCount::ptr UserCountData::getCountFromCache(const std::string &uid)
    {
    }
    void UserCountData::insertToCache(const std::string &uid, const UserCount::ptr &uc)
    {
    }
    void UserCountData::updateCountToCache(const std::string &uid,
                                           const std::string &ckey, int count)
    {
    }

    std::string UserCountData::getCacheKey(const std::string &uid)
    {
        return _prefix + uid;
    }

}