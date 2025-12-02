#include "follow.h"

namespace vp_data
{
    void FollowData::insert(const std::string &follower_uid,
                            const std::string &followed_uid)
    {
        try
        {
            Follow follow(follower_uid, followed_uid);
            _mysql.persist(follow);
        }
        catch (const odb::exception &e)
        {
            ERR("向数据库新增数据失败，{}-{}--{}", follower_uid, followed_uid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    void FollowData::insert(vp_data::Follow follow)
    {
        try
        {
            _mysql.persist(follow);
        }
        catch (const odb::exception &e)
        {
            ERR("向数据库新增数据失败，{}-{}--{}", follow.follower_uid(), follow.followed_uid(), e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    void FollowData::remove(const std::string &follower_uid,
                            const std::string &followed_uid)
    {

        try
        {
            Follow follow(follower_uid, followed_uid);
            using Query = odb::query<Follow>;
            _mysql.erase_query<Follow>(
                Query::follower_uid == follower_uid &&
                Query::followed_uid== followed_uid);
        }
        catch (const odb::exception &e)
        {
            ERR("向数据库删除数据失败，{}-{}--{}", follower_uid, followed_uid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    bool FollowData::is_followed(const std::string &follower_uid,
                                 const std::string &followed_uid)
    {
        using Query = odb::query<Follow>;
        auto result = _mysql.query<Follow>(
            Query::follower_uid == follower_uid &&
            Query::followed_uid == followed_uid);
        return result.size() > 0;
    }
}