
#include "video_catgory_tag.h"


namespace vp_data
{

    void VideoCatgoryTagData::insert(const string &vid, unsigned int cid, unsigned int tid){
        try{
            VideoCatgoryTag vct(vid, cid, tid);
            _mysql.persist(vct);
        }catch(const odb::exception& e){
            ERR("向数据库新增视频分类标签信息失败: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    void VideoCatgoryTagData::remove(const string &vid){
        try{
            using Query = odb::query<VideoCatgoryTag>;
            _mysql.erase_query<VideoCatgoryTag>(Query::video_id == vid);
        }catch(const odb::exception& e){
            ERR("从数据库删除视频分类标签信息失败: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
    void VideoCatgoryTagData::getCatgoryTags(const string &vid, unsigned int &cid, std::vector<unsigned int> &tags){
        try{
            using Query = odb::query<VideoCatgoryTag>;
            using Result = odb::result<VideoCatgoryTag>;
            Result result (_mysql.query<VideoCatgoryTag>(Query::video_id == vid));
            if (!result.empty()){
                cid = result.begin()->catgory_id();
            }else return ;
            for (auto& r : result){
                if (cid != r.catgory_id()){
                    ERR("一个视频仅能够有一个分类，但是数据库中有多个分类：{}", vid);
                    throw vp_error::VPException(vp_error::VpError::DATA_ERROR);
                }
                cid = r.catgory_id();
                tags.emplace_back(r.tag_id());
            }
        }catch(const odb::exception& e){
            ERR("从数据库获取视频分类标签信息失败: {}-{}", vid, e.what());
            throw vp_error::VPException(vp_error::VpError::DATABASE_OP_FAILED);
        }
    }
}