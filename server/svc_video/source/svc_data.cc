#include "svc_data.h"
#include <video_catgory_tag.h>
namespace svc_video
{

    SvcData::SvcData(const std::shared_ptr<sw::redis::Redis> &_redis,
                     const std::shared_ptr<odb::database> &_mysql,
                     const vp_data::CacheSync::ptr &_cache_to_db_sync,
                     const vp_data::CacheSync::ptr &_cache_delete_sync,
                     const vp_data::RemoveCache::ptr &del_sync,
                     const biteics::ESClient::ptr &_es_client,
                     const bitemq::Publisher::ptr &_del_file_publisher,
                     const bitemq::Publisher::ptr &_transcode_publisher) : _redis(_redis),
                                                                           _mysql(_mysql),
                                                                           _cache_to_db_sync(_cache_to_db_sync),
                                                                           _cache_delete_sync(_cache_delete_sync),
                                                                           _es_client(_es_client),
                                                                           _del_file_publisher(_del_file_publisher),
                                                                           _transcode_publisher(_transcode_publisher),
                                                                           _del_sync(del_sync)
    {
    }

    string SvcData::getSessionUser(const string &ssid, odb::transaction &mtx, sw::redis::Transaction &rtx)
    {

        SessionData sd(mtx, rtx, _del_sync);
        auto ss = sd.selectBySid(ssid);
        if (!ss)
        {
            ERR("会话信息不存在： {}", ssid);
            throw vp_error::VPException(vp_error::VpError::SESSION_INVALID);
        }
        auto cur_uid = ss->user_id();
        if (!cur_uid)
        {
            ERR("会话信息中没有用户信息 {}", ssid);
            throw vp_error::VPException(vp_error::VpError::SESSION_NOT_LOGIN);
        }

        return *cur_uid;
    }

    // 向外提供的接口
    void SvcData::newVideo(const string &ssid, const api_message::NewVideoInfo &info)
    {
        try
        {
            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction(false, false);

            // 1. 通过会话id  获取会话信息id 提取当前上传用户的id （若会话不不存在就直接抛异常）
            auto cur_uid = getSessionUser(ssid, mtx, rtx);
            // 2. 构造视频原信息 初始化庄涛为转码状态
            Video video;
            video.set_status(VideoStatus::TRANSCODING);
            video.set_video_id(biteutil::Random::code(uuid_length));
            video.set_title(info.videotitle());
            video.set_summary(info.videodesc());
            video.set_cover_fid(info.photofieldid());
            video.set_video_fid(info.videofieldid());
            video.set_uploader_uid(cur_uid);
            video.set_duration(info.duartion());
            video.set_size(info.videosize());
            video.set_upload_time(boost::posix_time::second_clock::universal_time());
            video.set_play_count(0);
            // 3. 向数据库新增信息
            VideoData vd(mtx, rtx, _cache_to_db_sync);
            vd.insert(video);
            // 4. 向数据库新增分类标签信息
            VideoCatgoryTagData vctd(mtx);
            for (int i = 0; i < info.videotag_size(); i++)
            {
                vctd.insert(video.video_id(), info.videotype(), info.videotag(i));
            }
            // 5. 发布视频转码信息
            api_message::HLSTranscodeMsg msg;
            msg.add_video_id(video.video_id());
            _transcode_publisher->publish(msg.SerializeAsString());

            // 提交事务
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            ERR("新增视频失败, {}", e.what());
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("新增视频失败, {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    void SvcData::delVideo(const string &ssid, const string &vid)
    {
        try
        {
            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction(false, false);

            // 1. 通过会话id  获取会话信息id 提取当前上传用户的id （若会话不不存在就直接抛异常）
            auto cur_uid = getSessionUser(ssid, mtx, rtx);
            // 3. 通过视频的id 获取视频信息 并删除（判断上传用户是否一致）
            VideoData vd(mtx, rtx, _cache_to_db_sync);
            auto video = vd.get(vid);
            if (!video)
            {
                ERR("视频信息不存在：{}", vid);
                throw vp_error::VPException(vp_error::VpError::VIDEO_NOT_EXISTS);
            }
            UserIdentifyRoleData uird(mtx, rtx, _del_sync);
            bool ret = uird.hasIdentify(cur_uid, IdentifyType::ADMIN);
            if (video->uploader_uid() != cur_uid && !ret)
            {
                ERR("您既不是视频上传者也不具有管理员权限，不能删除该视频： {}", vid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            // 同步视频列表缓存
            VideoCatgoryTagData vctd(mtx);
            unsigned int catgory_id;
            std::vector<unsigned int> tag_ids;
            vctd.getCatgoryTags(vid, catgory_id, tag_ids);

            vd.remove(vid);
            // 5. 删除视频分类标签
            vctd.remove(vid);
            // 6. 删除视频点赞信息
            VideoLikeData vld(mtx);
            // 7. 删除视频弹幕信息
            BarrageData bd(mtx);
            bd.remove(vid);
            // 8. 删除搜索引擎信息
            VideoSearchData vsd(_es_client);
            vsd.remove(vid);
            // 9. 删除视频文件
            api_message::DeleteFileMsg msg;
            msg.add_file_id(video->video_fid());
            msg.add_file_id(video->cover_fid());
            _del_file_publisher->publish(msg.SerializeAsString());

            // 将同步操作放在最后是最合适的
            VideoIdListData vild(mtx, rtx, _cache_delete_sync);
            vild.syncPageListCache(video->video_id(), video->uploader_uid(), catgory_id, tag_ids);

            // 提交事务
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            ERR("删除视频失败, {}", e.what());
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("删除视频失败, {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    bool SvcData::judgeVideo(const string &ssid, const string &vid)
    {
        try
        {

            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction(false, false);
            // 通过会话id 获取会话信息 提取当前上传用户 id
            auto cur_uid = getSessionUser(ssid, mtx, rtx);
            // 判断用户是否对指定视频点赞
            VideoLikeData vld(mtx);
            bool ret = vld.judge(vid, cur_uid);
            mtx.commit();
            return ret;
        }
        catch (const vp_error::VPException &e)
        {
            ERR("判断点赞视频失败, {}", e.what());
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("判断点赞视频失败, {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    void SvcData::likeVideo(const string &ssid, const string &vid)
    {
        try
        {
            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction(false, false);
            // 通过会话id 获取会话信息 提取当前上传用户 id
            auto cur_uid = getSessionUser(ssid, mtx, rtx);
            //    判断用户是否对这个视频点赞
            VideoLikeData vld(mtx);
            auto result = vld.judge(vid, cur_uid);
            if (result)
            {
                vld.cancel(vid, cur_uid);
            }
            else
            {
                vld.insert(vid, cur_uid);
            }
            // 更新缓存中的视频点赞量 以及用户视频的点赞量
            VideoCountData vcd(mtx, rtx, _cache_to_db_sync);
            vcd.updateLikeCount(vid, result ? -1 : 1);
            UserCountData ucd(mtx, rtx);
            ucd.updataLikeCount(cur_uid, result ? -1 : 1);
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            ERR("点赞视频失败, {}", e.what());
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("点赞视频失败, {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }

    void SvcData::playVideo(const string &ssid, const string &vid)
    {
        try
        {
            // 初始化 事务
            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction(false, false);
            // 通过会话id 获取会话信息 提取当前上传用户 id
            auto cur_uid = getSessionUser(ssid, mtx, rtx);
            // 通过视频Id 获取视频信息
            VideoData vd(mtx, rtx, _cache_to_db_sync);
            auto video = vd.get(vid);
            if (!video)
            {
                ERR("视频信息不存在：{}", vid);
                throw vp_error::VPException(vp_error::VpError::VIDEO_NOT_EXISTS);
            }
            // 更新视频播放量
            VideoCountData vcd(mtx, rtx, _cache_to_db_sync);
            vcd.updatePlayCount(vid, 1);
            // 更新用户播放量
            UserCountData ucd(mtx, rtx);
            ucd.updataPlayCount(video->uploader_uid(), 1);
            // 提交事务
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            ERR("播放视频失败, {}", e.what());
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("播放视频失败, {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    void SvcData::newBarrage(const string &ssid, const api_message::BarrageInfo &info)
    {
        try
        {
            //  初始化 事务
            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction(false, false);
            // 通过会话id 获取会话信息 提取当前上传用户 id
            auto cur_uid = getSessionUser(ssid, mtx, rtx);
            // 构造弹幕信息
            Barrage barrage;
            barrage.set_barrage_id(biteutil::Random::code(uuid_length));
            barrage.set_video_id(info.videoid());
            barrage.set_user_id(cur_uid);
            barrage.set_content(info.barragecontent());
            barrage.set_time(info.barragetime());
            // 向数据库新增弹幕信息
            BarrageData bd(mtx);
            bd.insert(barrage);
            // 提交事务
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            ERR("新增弹幕失败, {}", e.what());
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("新增弹幕失败, {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    std::vector<api_message::BarrageInfo> SvcData::getBarrage(const string &ssid, const string &vid)
    {

        try
        {
            // 首先构造事务
            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction(false, false);
            // 通过视频Id 获取弹幕列表
            std::vector<api_message::BarrageInfo> barrage_list;
            // 保证高实时性，所以直接从数据库拿取
            vp_data::BarrageData bd(mtx);
            auto barrages = bd.list(vid);
            for (auto barrage : barrages)
            {
                api_message::BarrageInfo info;
                info.set_barrageid(barrage->barrage_id());
                info.set_barragecontent(barrage->content());
                info.set_barragetime(barrage->time());
                info.set_userid(barrage->user_id());
                barrage_list.emplace_back(info);
            }
            // 提交事务
            mtx.commit();
            return barrage_list;
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取弹幕失败, {}", e.what());
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("获取弹幕失败, {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }

    void SvcData::checkVideo(const string &ssid, const string &vid, bool result)
    {
        // 1. 初始化对象
        odb::transaction mtx(_mysql->begin());
        auto rtx = _redis->transaction(false, false);
        // 2. 通过会话Id 获取会话信息 提取操作用户 Id
        auto cur_uid = getSessionUser(ssid, mtx, rtx);
        UserIdentifyRoleData uird(mtx, rtx, _del_sync);
        bool ret = uird.hasIdentify(cur_uid, IdentifyType::ADMIN);
        if (!ret)
        {
            ERR("当前用户不具有管理员身份：{}-{}", ssid, cur_uid);
            throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
        }

        // 判断该管理员是否为启用状态
        UserData ud(mtx, rtx, _del_sync);
        ret = ud.isEnabled(cur_uid);
        if (!ret)
        {
            ERR("当前用户未启用：{}-{}", ssid, cur_uid);
            throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
        }
        // 通过视频Id  从数据库获取视频信息
        VideoData vd(mtx, rtx, _cache_to_db_sync);
        auto video = vd.getFromDB(vid);
        if (!video)
        {
            ERR("视频信息不存在：{}", vid);
            throw vp_error::VPException(vp_error::VpError::VIDEO_NOT_EXISTS);
        }
        // 更新视频信息
        video->set_status(result ? VideoStatus::ONLINE : VideoStatus::REJECT);
        video->set_auditor_uid(cur_uid);
        vd.update(video);
        // 7. 审核状态为通过 则向搜索引擎添加数据
        if (result)
        {
            VideoSearchData vsd(_es_client);
            vsd.insert(video->video_id(), video->title(), *video->summary(), true);

            VideoCatgoryTagData vctd(mtx);
            unsigned int catgory_id;
            std::vector<unsigned int> tag_ids;
            vctd.getCatgoryTags(vid, catgory_id, tag_ids);
            VideoIdListData vild(mtx, rtx, _cache_delete_sync);
            vild.syncPageListCache(video->video_id(), video->uploader_uid(), catgory_id, tag_ids);
        }
        // 提交事务
        mtx.commit();
    }
    void SvcData::onLineVideo(const std::string &ssid, const std::string &vid)
    {
        try
        {
            // 初始化事务
            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction(false, false);
            // 通过会话Id 获取会话信息 提取操作用户 Id
            auto cur_uid = getSessionUser(ssid, mtx, rtx);
            // 判断用户是否为管理员
            UserIdentifyRoleData uird(mtx, rtx, _del_sync);
            bool ret = uird.hasIdentify(cur_uid, IdentifyType::ADMIN);
            if (ret == false)
            {
                ERR("当前用户不是管理员：{}-{}", ssid, cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            // 判断该管理员是否为启用状态
            UserData ud(mtx, rtx, _del_sync);
            ret = ud.isEnabled(cur_uid);
            if (ret == false)
            {
                ERR("当前用户未启用：{}-{}", ssid, cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            // 通过视频Id  从数据库获取视频信息
            VideoData vd(mtx, rtx, _cache_to_db_sync);
            auto video = vd.getFromDB(vid);
            if (!video)
            {
                ERR("视频信息不存在：{}", vid);
                throw vp_error::VPException(vp_error::VpError::VIDEO_NOT_EXISTS);
            }
            // 更新视频信息
            video->set_status(VideoStatus::ONLINE);
            vd.update(video);
            // 将es中的检索状态改为 true
            VideoSearchData vsd(_es_client);
            auto desc = *video->summary();
            vsd.update(video->video_id(), video->title(), desc, true);
            // 提交事务
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            ERR("上线视频失败, {}", e.what());
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("上线视频失败, {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    void SvcData::offLineVideo(const std::string &ssid, const std::string &vid)
    {
        try
        {
            // 初始化事务
            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction(false, false);
            // 通过会话Id 获取会话信息 提取操作用户 Id
            auto cur_uid = getSessionUser(ssid, mtx, rtx);
            // 判断用户是否为管理员
            UserIdentifyRoleData uird(mtx, rtx, _del_sync);
            bool ret = uird.hasIdentify(cur_uid, IdentifyType::ADMIN);
            if (ret == false)
            {
                ERR("当前用户不是管理员：{}-{}", ssid, cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            // 判断该管理员是否为启用状态
            UserData ud(mtx, rtx, _del_sync);
            ret = ud.isEnabled(cur_uid);
            if (ret == false)
            {
                ERR("当前用户未启用：{}-{}", ssid, cur_uid);
                throw vp_error::VPException(vp_error::VpError::PERMISSION_DENIED);
            }
            // 通过视频Id  从数据库获取视频信息
            VideoData vd(mtx, rtx, _cache_to_db_sync);
            auto video = vd.getFromDB(vid);
            if (!video)
            {
                ERR("视频信息不存在：{}", vid);
                throw vp_error::VPException(vp_error::VpError::VIDEO_NOT_EXISTS);
            }
            // 更新视频信息
            video->set_status(VideoStatus::OFFLINE);
            vd.update(video);
            // 将es中的检索状态改为 false
            VideoSearchData vsd(_es_client);
            auto desc = *video->summary();
            vsd.update(video->video_id(), video->title(), desc, false);

            VideoCatgoryTagData vctd(mtx);
            unsigned int catgory_id;
            std::vector<unsigned int> tag_ids;
            vctd.getCatgoryTags(vid, catgory_id, tag_ids);
            VideoIdListData vild(mtx, rtx, _cache_delete_sync);
            vild.syncPageListCache(video->video_id(), video->uploader_uid(), catgory_id, tag_ids);
            // 提交事务
            mtx.commit();
        }
        catch (const vp_error::VPException &e)
        {
            ERR("下线视频失败, {}", e.what());
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("下线视频失败, {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }

    std::vector<api_message::VideoInfo> SvcData::getDetailVideoList(odb::transaction &mtx, sw::redis::Transaction &rtx,
                                                                    const std::vector<string> &vid_list)
    {
        std::vector<api_message::VideoInfo> result;
        // 若列表不为空就获取相关视频信息
        VideoData vd(mtx, rtx, _cache_to_db_sync);
        auto video_map = vd.list(vid_list);

        // 若列表不为空就获取相关用户信息
        std::unordered_set<string> uids;
        for (auto &video : video_map)
        {
            uids.emplace(video.second->uploader_uid());
        }
        UserData ud(mtx, rtx, _del_sync);
        auto user_list = ud.getListById(uids);
        // 组织响应进行返回
        for (auto &vid : vid_list)
        {
            if (!video_map.count(vid))
            {
                ERR("没有找到视频信息: {}", vid);
                continue;
            }
            auto &video = video_map[vid];
            if (user_list.count(video->uploader_uid()) == 0)
            {
                ERR("没有找到用户信息: {}", video->uploader_uid());
                continue;
            }

            // 获取视频统计数据
            VideoCountData vcd(mtx, rtx, _cache_to_db_sync);
            auto count = vcd.getCount(vid);
            if (!count)
            {
                ERR("没有找到视频的统计信息: {}", vid);
                continue;
            }

            // 获取视频分类标签视频
            VideoCatgoryTagData vctd(mtx);
            unsigned int catgory_id;
            std::vector<unsigned int> tag_ids;
            vctd.getCatgoryTags(vid, catgory_id, tag_ids);
            // 获取视频封面信息
            // 组织视频信息

            api_message::VideoInfo info;

            info.set_videoid(vid);
            info.set_userid(video->uploader_uid());
            info.set_useravatarid(*user_list[video->uploader_uid()]->avatar_id());
            info.set_nickname(user_list[video->uploader_uid()]->nickname());
            info.set_videotype(catgory_id);
            for (auto &tag_id : tag_ids)
                info.add_videotag(tag_id);
            info.set_videofileid(video->video_fid());
            info.set_photofileid(video->cover_fid());
            info.set_likecount(count->like_count);
            info.set_playcount(count->play_count);
            info.set_videosize(video->size());
            info.set_videodesc(*video->summary());
            info.set_videotitle(video->title());
            info.set_videoduration(video->duration());
            info.set_videouptime(boost::posix_time::to_simple_string(video->upload_time()));
            info.set_videostatus(static_cast<int>(video->status()));

            result.emplace_back(info);
        }
        return result;
    }
    std::vector<api_message::VideoInfo> SvcData::getUserPageList(const string &ssid, std::optional<string> &uid, const int &page, const int &size)
    {

        try
        {
            // 初始化事务
            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction(false, false);
            // 通过会话获取会话信息 提取操作用户Id
            auto cur_uid = getSessionUser(ssid, mtx, rtx);
            auto target_uid = uid.value_or(cur_uid);
            // 判断用户Id 是否存在 若不存在就是用操作用户Id
            VideoIdListData vild(mtx, rtx, _cache_to_db_sync);
            // 通过用户Id 获取用户视频Id列表
            auto vid_list = vild.getUserPageList(target_uid, page, size);
            auto result = getDetailVideoList(mtx, rtx, vid_list);
            // 提交事务
            mtx.commit();

            return result;
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取用户视频列表失败, {}", e.what());
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("获取用户视频列表失败, {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    std::vector<api_message::VideoInfo> SvcData::getStatusPageList(VideoStatus status, const int &page, const int &size, size_t &total)
    {
        try
        {
            // 初始化事务
            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction(false, false);
            // 通过用户Id 获取用户视频Id列表
            VideoIdListData vild(mtx, rtx, _cache_to_db_sync);
            auto List = vild.getStatusPageList(status, page, size);
            std::vector<string> vid_list;
            for (auto &item : List->videos)
                vid_list.emplace_back(item->video_id());
            std::vector<api_message::VideoInfo> result;
            // 若列表不为空就获取相关视频信息
            VideoData vd(mtx, rtx, _cache_to_db_sync);
            auto video_map = vd.list(vid_list);

            // 若列表不为空就获取相关用户信息
            std::unordered_set<string> uids;
            for (auto &video : video_map)
            {
                uids.emplace(video.second->uploader_uid());
                uids.emplace(*video.second->auditor_uid());
            }
            UserData ud(mtx, rtx, _del_sync);
            auto user_list = ud.getListById(uids);
            // 组织响应进行返回
            for (auto &vid : vid_list)
            {
                if (!video_map.count(vid))
                {
                    ERR("没有找到视频信息: {}", vid);
                    continue;
                }
                auto &video = video_map[vid];
                if (user_list.count(video->uploader_uid()) == 0)
                {
                    ERR("没有上传者信息: {}", video->uploader_uid());
                    continue;
                }
                vp_data::User::ptr uploader, auditor_user;
                uploader = user_list[video->uploader_uid()];
                if (video->auditor_uid())
                {
                    if (user_list.count(*video->auditor_uid()) == 0)
                    {
                        ERR("没有审核者信息: {}", *video->auditor_uid());
                        continue;
                    }
                    auditor_user = user_list[*video->auditor_uid()];
                }
                // 获取视频统计数据
                VideoCountData vcd(mtx, rtx, _cache_to_db_sync);
                auto count = vcd.getCount(vid);
                if (!count)
                {
                    ERR("没有找到视频的统计信息: {}", vid);
                    continue;
                }

                // 获取视频分类标签视频
                VideoCatgoryTagData vctd(mtx);
                unsigned int catgory_id;
                std::vector<unsigned int> tag_ids;
                vctd.getCatgoryTags(vid, catgory_id, tag_ids);
                // 获取视频封面信息
                // 组织视频信息

                api_message::VideoInfo info;

                info.set_videoid(vid);
                info.set_userid(video->uploader_uid());
                info.set_useravatarid(*user_list[video->uploader_uid()]->avatar_id());
                info.set_nickname(user_list[video->uploader_uid()]->nickname());
                info.set_videotype(catgory_id);
                for (auto &tag_id : tag_ids)
                    info.add_videotag(tag_id);
                info.set_videofileid(video->video_fid());
                info.set_photofileid(video->cover_fid());
                info.set_likecount(count->like_count);
                info.set_playcount(count->play_count);
                info.set_videosize(video->size());
                info.set_videodesc(*video->summary());
                info.set_videotitle(video->title());
                info.set_videoduration(video->duration());
                info.set_videouptime(boost::posix_time::to_simple_string(video->upload_time()));
                info.set_videostatus(static_cast<int>(video->status()));

                info.set_checkerid(*video->auditor_uid());
                if (auditor_user)
                    info.set_checkeravatar(*auditor_user->avatar_id());
                if (auditor_user)
                    info.set_checkername(*auditor_user->bakname());
                result.emplace_back(info);
            }
            total = List->total;
            // 提交事务
            mtx.commit();

            return result;
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取状态视频列表失败, {}", e.what());
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("获取状态视频列表失败, {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    std::vector<api_message::VideoInfo> SvcData::
        getMainPageList(const int &page, const int &size)
    {
        try
        {
            // 初始化事务
            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction(false, false);
            // 通过会话获取会话信息 提取操作用户Id
            // 判断用户Id 是否存在 若不存在就是用操作用户Id
            VideoIdListData vild(mtx, rtx, _cache_to_db_sync);
            // 通过用户Id 获取用户视频Id列表
            auto vid_list = vild.getMainPageList(page, size);
            auto result = getDetailVideoList(mtx, rtx, vid_list);
            // 提交事务
            mtx.commit();

            return result;
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取主页视频列表失败, {}", e.what());
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("获取主页视频列表失败, {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    std::vector<api_message::VideoInfo> SvcData::
        getCatgoryPageList(int catgory_id, const int &page, const int &size)
    {
        try
        {
            // 初始化事务
            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction(false, false);
            // 判断用户Id 是否存在 若不存在就是用操作用户Id
            VideoIdListData vild(mtx, rtx, _cache_to_db_sync);
            // 通过用户Id 获取用户视频Id列表
            auto vid_list = vild.getCatgoryPageList(catgory_id, page, size);
            auto result = getDetailVideoList(mtx, rtx, vid_list);
            // 提交事务
            mtx.commit();

            return result;
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取分类视频列表失败, {}", e.what());
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("获取分类视频列表失败, {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    std::vector<api_message::VideoInfo> SvcData::
        getTagPageList(size_t tag_id, const int &page, const int &size)
    {
        try
        {
            // 初始化事务
            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction(false, false);
            // 判断用户Id 是否存在 若不存在就是用操作用户Id
            VideoIdListData vild(mtx, rtx, _cache_to_db_sync);
            // 通过用户Id 获取用户视频Id列表
            auto vid_list = vild.getTagPageList(tag_id, page, size);
            auto result = getDetailVideoList(mtx, rtx, vid_list);
            // 提交事务
            mtx.commit();

            return result;
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取标签视频列表失败, {}", e.what());
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("获取标签视频列表失败, {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }
    std::vector<api_message::VideoInfo> SvcData::
        getSearchPageList(const string &search_key, const int &page, const int &size)
    {
        try
        {
            // 初始化事务
            odb::transaction mtx(_mysql->begin());
            auto rtx = _redis->transaction(false, false);
            // 判断用户Id 是否存在 若不存在就是用操作用户Id
            VideoSearchData vsd(_es_client);
            // 通过用户Id 获取用户视频Id列表
            auto vid_list = vsd.search(search_key, page, size);
            auto result = getDetailVideoList(mtx, rtx, vid_list);
            // 提交事务
            mtx.commit();

            return result;
        }
        catch (const vp_error::VPException &e)
        {
            ERR("获取搜索视频列表失败, {}", e.what());
            throw e;
        }
        catch (const std::exception &e)
        {
            ERR("获取搜索视频列表失败, {}", e.what());
            throw vp_error::VPException(vp_error::VpError::SERVER_INERNAL_ERROR);
        }
    }

    void SvcData::deleteSync(std::shared_ptr<sw::redis::Redis> &_redis, const char *body, size_t len)
    {
        api_message::DeleteCacheMsg msg;
        if (!msg.ParseFromArray(body, len))
        {
            ERR("队列消息反序列化失败!");
            return;
        }
        int sz = msg.key_size();
        for (int i = 0; i < sz; i++)
        {
            auto key = msg.key(i);
            _redis->del(key);
            INF("收到缓存同步消息: {}", key);
        }
    }
    void SvcData::cacheToDBSync(
        std::shared_ptr<odb::database> _mysql,
        std::shared_ptr<sw::redis::Redis> _redis,
        vp_data::CacheSync::ptr del_cache_sync,
        const char *body, size_t len)
    {
        api_message::CacheToDBMsg msg;
        if (!msg.ParseFromArray(body, len))
        {
            ERR("队列消息反序列化失败!");
            return;
        }
        int sz = msg.video_id_size();
        for (int i = 0; i < sz; i++)
        {
            auto key = msg.video_id(i);
            INF("收到缓存同步消息: {}", key);
            VideoCountData::syncCacheToDB(key, _mysql, _redis, del_cache_sync);
        }
    }

}