#include "video_like.h"

namespace vp_data
{

    void VideoLikeData::insert(const std::string &vid, const std::string &uid)
    {
        try{
            VideoLike vl(uid, vid);
            _mysql.persist(vl);
        }catch(const odb::exception& e){
            ERR("向数据库新增视频点赞信息失败: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    void VideoLikeData::cancel(const std::string &vid, const std::string &uid)
    {
         try{
            using Query = odb::query<VideoLike>;
            _mysql.erase_query<VideoLike>(Query::video_id == vid && Query::user_id == uid);
        }catch(const odb::exception& e){
            ERR("向数据库取消视频点赞信息失败: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    bool VideoLikeData::judge(const std::string &vid, const std::string &uid)
    {
        try{
            using Query = odb::query<VideoLike>;
            using Result = odb::result<VideoLike>;

            VideoLike::ptr vl(_mysql.query_one<VideoLike>(Query::video_id == vid && Query::user_id == uid));

            return vl.get() != nullptr;
        }catch(const odb::exception& e){
            ERR("从数据库判断视频点赞信息失败: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);;
        }
    }
    // 删除所有视频点赞消息,当视频被删除时,使用
    void VideoLikeData::remove(const std::string &vid)
    {
        try{
            using Query = odb::query<VideoLike>;
            _mysql.erase_query<VideoLike>(Query::video_id == vid);
        }catch(const odb::exception& e){
            ERR("从数据库删除视频点赞信息失败: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }


}