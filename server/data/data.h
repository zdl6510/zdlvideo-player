#pragma once
#include <string>
#include <iostream>
#include <optional>
#include <memory>
#include <cstddef>
#include <boost/date_time/posix_time/posix_time.hpp>
#include <odb/nullable.hxx>
#include <odb/core.hxx>
namespace vp_data
{

        using string = std::string;

        enum class VideoStatus
        {
                UNKONWN = 0,
                AUDITING,
                ONLINE,
                REJECT,
                OFFLINE,
                TRANSCODING,
                TRANSCODE_FAILED
        };
        enum class UserStatus
        {
                UNKONWN = 0,
                ENABLED,
                DISABLED
        };

        // 超级管理员, 管理员 登录用户 未登录用户
        enum class RoleType
        {
                UNKONWN = 0,
                ADMIN_SUPER,
                ADMIN_NORMAL,
                USER_NORMAL,
                USER_GUEST
        };
        enum class IdentifyType
        {
                UNKONWN = 0,
                NORMAL,
                ADMIN
        };
#pragma db object table("tbl_session_meta")
        class Session
        {
        public:
                using ptr = std::shared_ptr<Session>;
                Session();
                Session(const std::string &session_id, const std::string &user_id);
                Session(const std::string &session_id);
                // 获取
                size_t id() const;
                std::string session_id() const;
                odb::nullable<std::string> user_id() const;
                // 设置
                void set_id(size_t id);
                void set_session_id(const std::string &session_id);
                void set_user_id(const odb::nullable<std::string> &user_id);

        private:
                friend class odb::access;
#pragma db id auto // 自增索引
                size_t _id;
#pragma db unique type("VARCHAR(64)")
                std::string _session_id;
#pragma db index type("VARCHAR(64)")
                odb::nullable<std::string> _user_id; // 用户Id可能不存在
        };

// 通过view来获取智能指针对象
#pragma db view object(Session) \
    query((?))
        struct SessionPtr
        {
                using ptr = std::shared_ptr<SessionPtr>;
                std::shared_ptr<Session> session;
        };

#pragma db object table("tbl_file_meta")
        class File
        {
        public:
                using ptr = std::shared_ptr<File>;
                File();
                File(const std::string &file_id, const std::string &uploader_uid,
                     const std::string &path, size_t size, const std::string &mime);
                // 获取
                size_t id() const;
                std::string file_id() const;
                std::string uploader_uid() const;
                std::string path() const;
                size_t size() const;
                std::string mime() const;
                // 设置
                void set_id(size_t id);
                void set_file_id(const std::string &file_id);
                void set_uploader_uid(const std::string &uploader_uid);
                void set_path(const std::string &path);
                void set_size(size_t size);
                void set_mime(const std::string &mime);

        private:
                friend class odb::access;
#pragma db id auto // 自增索引
                size_t _id;
#pragma db unique type("VARCHAR(64)")
                std::string _file_id;
#pragma db index type("VARCHAR(64)")
                std::string _uploader_uid;
#pragma db type("VARCHAR(64)")
                std::string _path;
                size_t _size;
#pragma db type("VARCHAR(32)")
                std::string _mime;
        };

#pragma db object table("tbl_identify_meta")
        class Identify
        {
        public:
                using ptr = std::shared_ptr<Identify>;
                Identify();
                Identify(const std::string &identify_id, IdentifyType type, const std::string &name);

                size_t id() const;
                std::string identify_id() const;
                IdentifyType type() const;
                std::string name() const;

                void set_id(size_t id);
                void set_identify_id(const std::string &identify_id);
                void set_type(IdentifyType type);
                void set_name(const std::string &name);

        private:
                friend class odb::access;
#pragma db id auto // 自增索引
                size_t _id;
#pragma db unique type("VARCHAR(64)")
                std::string _identify_id;
#pragma db unique type("TINYINT")
                IdentifyType _type;
#pragma db type("VARCHAR(64)")
                std::string _name;
        };

#pragma db object table("tbl_role_meta")
        class Role
        {
        public:
                using ptr = std::shared_ptr<Role>;
                Role();
                Role(const std::string &role_id, RoleType type, const std::string &name);

                size_t id() const;
                std::string role_id() const;
                RoleType type() const;
                std::string name() const;

                void set_id(size_t id);
                void set_role_id(const std::string &role_id);
                void set_type(RoleType type);
                void set_name(const std::string &name);

        private:
                friend class odb::access;
#pragma db id auto // 自增索引
                size_t _id;
#pragma db unique type("VARCHAR(64)")
                std::string _role_id;
#pragma db unique type("TINYINT")
                RoleType _type;
#pragma db type("VARCHAR(64)")
                std::string _name;
        };

#pragma db object table("tbl_operator_meta")
        class Operator
        {
        public:
                using ptr = std::shared_ptr<Operator>;
                Operator();
                Operator(const std::string &operator_id, const std::string &op_url, const std::string &name);

                size_t id() const;
                std::string operator_id() const;
                std::string op_url() const;
                std::string name() const;

                void set_id(size_t id);
                void set_operator_id(const std::string &operator_id);
                void set_op_url(const std::string &op_url);
                void set_name(const std::string &name);

        private:
                friend class odb::access;
#pragma db id auto // 自增索引
                size_t _id;
#pragma db unique type("VARCHAR(64)")
                std::string _operator_id;
#pragma db unique type("VARCHAR(64)")
                std::string _op_url;
#pragma db type("VARCHAR(64)")
                std::string _name;
        };

#pragma db object table("tbl_user_meta")
        class User
        {
        public:
                using ptr = std::shared_ptr<User>;
                User();
                User(const std::string &user_id, const std::string &email);
                size_t id() const;
                std::string user_id() const;
                std::string email() const;
                std::string nickname() const;
                odb::nullable<std::string> bakname() const;
                odb::nullable<std::string> password() const;
                odb::nullable<std::string> phone() const;
                UserStatus status() const;
                odb::nullable<std::string> avatar_id() const;
                odb::nullable<std::string> remark() const;
                boost::posix_time::ptime register_time() const;

                void set_id(size_t id);
                void set_user_id(const std::string &user_id);
                void set_email(const std::string &email);
                void set_nickname(const std::string &nickname);
                void set_bakname(const odb::nullable<std::string> &bakname);
                void set_password(const odb::nullable<std::string> &password);
                void set_phone(const odb::nullable<std::string> &phone);
                void set_status(UserStatus status);
                void set_avatar_id(const odb::nullable<std::string> &avatar_id);
                void set_remark(const odb::nullable<std::string> &remark);
                void set_register_time(const boost::posix_time::ptime &register_time);

        private:
                friend class odb::access;
#pragma db id auto // 自增索引
                size_t _id;
// 用户id 手机号 邮箱 密码 昵称 备用昵称 状态
// 文件头像id 备注信息 注册时间
#pragma db unique type("VARCHAR(64)")
                std::string _user_id;
#pragma db unique type("VARCHAR(64)")
                std::string _email;
#pragma db unique type("VARCHAR(64)")
                std::string _nickname;
#pragma db unique type("VARCHAR(64)")
                odb::nullable<std::string> _bakname;
#pragma db type("VARCHAR(64)")
                odb::nullable<std::string> _password;
#pragma db index type("VARCHAR(64)")
                odb::nullable<std::string> _phone;

#pragma db index type("TINYINT")
                UserStatus _status;
#pragma db type("VARCHAR(64)")
                odb::nullable<std::string> _avatar_id;
#pragma db type("VARCHAR(256)")
                odb::nullable<std::string> _remark;
#pragma db type("DATETIME")
                boost::posix_time::ptime _register_time;
        };

#pragma db object table("tbl_user_identify_role_meta")
        class UserIdentifyRole
        {
        public:
                using ptr = std::shared_ptr<UserIdentifyRole>;
                UserIdentifyRole();
                UserIdentifyRole(const std::string &user_id, const IdentifyType &identify_type, const RoleType &role_type);
                size_t id() const;
                std::string user_id() const;
                IdentifyType identify_type() const;
                RoleType role_type() const;

                void set_id(size_t id);
                void set_user_id(const std::string &user_id);
                void set_identify_type(IdentifyType identify_type);
                void set_role_type(RoleType role_type);

        private:
                friend class odb::access;
#pragma db id auto // 自增索引
                size_t _id;
#pragma db index type("VARCHAR(64)")
                std::string _user_id;
#pragma db index type("TINYINT")
                IdentifyType _identify_type;
#pragma db index type("TINYINT")
                RoleType _role_type;
        };

// 权限表
#pragma db object table("tbl_operator_role_meta")
        class OperatorRole
        {
        public:
                using ptr = std::shared_ptr<OperatorRole>;
                OperatorRole();
                OperatorRole(const std::string &operator_url, const RoleType &role_type);
                size_t id() const;
                std::string operator_url() const;
                RoleType role_type() const;

                void set_id(size_t id);
                void set_operator_url(const std::string &operator_url);
                void set_role_type(RoleType role_type);

        private:
                friend class odb::access;
#pragma db id auto // 自增索引
                size_t _id;
#pragma db index type("VARCHAR(64)")
                std::string _operator_url;
#pragma db index type("TINYINT")
                RoleType _role_type;
        };
        // 用户关注关系表
#pragma db object table("tbl_user_follow_meta")
        class Follow
        {
        public:
                using ptr = std::shared_ptr<Follow>;
                Follow();
                Follow(const std::string &user_id, const std::string &follow_uid);
                size_t id() const;
                std::string follower_uid() const;
                std::string followed_uid() const;

                void set_id(size_t id);
                void set_follower_uid(const std::string &follower_uid);
                void set_followed_uid(const std::string &followed_uid);

        private:
                friend class odb::access;
#pragma db id auto // 自增索引
                size_t _id;
#pragma db index type("VARCHAR(64)")
                std::string _follower_uid;
#pragma db index type("VARCHAR(64)")
                std::string _followed_uid;
        };
        // 视频元信息表
        // 未知 审核中 审核通过上架中 审核驳回 转码中 转码失败

#pragma db object table("tbl_video_meta")
        class Video
        {
        public:
                using ptr = std::shared_ptr<Video>;
                Video();
                Video(const std::string &video_id,
                      const std::string &title,
                      const std::string &summary,
                      const std::string &cover_fid,
                      const std::string &video_fid,
                      const std::string &uploader_uid,
                      const std::string &auditor_uid,
                      int play_count, int duration, int size,
                      const boost::posix_time::ptime &upload_time,
                      VideoStatus status);
                size_t id() const;
                std::string video_id() const;
                std::string title() const;
                odb::nullable<std::string> summary() const;
                std::string cover_fid() const;
                std::string uploader_uid() const;
                odb::nullable<std::string> auditor_uid() const;
                size_t play_count() const;
                size_t duration() const;
                size_t size() const;
                boost::posix_time::ptime upload_time() const;
                VideoStatus status() const;
                std::string video_fid() const;

                void set_id(size_t id);
                void set_video_id(const std::string &video_id);
                void set_title(const std::string &title);
                void set_summary(const std::string& summary);
                void set_cover_fid(const std::string &cover_fid);
                void set_uploader_uid(const std::string &uploader_uid);
                void set_auditor_uid(const std::string& auditor_uid);
                void set_play_count(size_t play_count);
                void set_duration(size_t duration);
                void set_size(size_t size);
                void set_upload_time(const boost::posix_time::ptime &upload_time);
                void set_status(VideoStatus status);
                void set_video_fid(const std::string &video_fid);

        private:
                friend class odb::access;
#pragma db id auto // 自增索引
                size_t _id;
// 视频id 视频标题 视频简介 视频封面文件Id 视频上传用户id
// 审核用户Id 播放量 视频时长 视频大小 上传时间 视频状态
#pragma db unique type("VARCHAR(64)")
                std::string _video_id;
#pragma db index type("VARCHAR(64)")
                std::string _title;
#pragma db type("VARCHAR(256)")
                odb::nullable<std::string> _summary;
#pragma db type("VARCHAR(64)")
                std::string _cover_fid;
#pragma db type("VARCHAR(64)")
                std::string _video_fid;
#pragma db type("VARCHAR(64)")
                std::string _uploader_uid;
#pragma db index type("VARCHAR(64)")
                odb::nullable<std::string> _auditor_uid;
#pragma db type("bigint")
                size_t _play_count;
#pragma db type("bigint")
                size_t _duration;
#pragma db type("bigint")
                size_t _size;
#pragma db type("DATETIME")
                boost::posix_time::ptime _upload_time;
#pragma db index type("TINYINT")
                VideoStatus _status;
        };

        // 视频点赞关系表

#pragma db object table("tbl_video_like_meta")
        class VideoLike
        {
        public:
                using ptr = std::shared_ptr<VideoLike>;
                VideoLike();
                VideoLike(const std::string &user_id, const std::string &video_id);
                size_t id() const;
                std::string user_id() const;
                std::string video_id() const;

                void set_id(size_t id);
                void set_user_id(const std::string &user_id);
                void set_video_id(const std::string &video_id);

        private:
                friend class odb::access;
#pragma db id auto // 自增索引
                size_t _id;
#pragma db index type("VARCHAR(64)")
                std::string _user_id;
#pragma db index type("VARCHAR(64)")
                std::string _video_id;
        };

        // 定义获取用户粉丝的视图结构 ： query = Follow::follower_uid = 'xxx'
#pragma db view object(Follow) \
    query((?))
        struct FollowerCount
        {
                using ptr = std::shared_ptr<FollowerCount>;
#pragma db column("COUNT(*)")
                size_t count;
        };

        //   定义获取用户关注的视图结构 ： query = Follow::followed_uid = 'xxx'
#pragma db view object(Follow) \
    query((?))
        struct FollowedCount
        {
                using ptr = std::shared_ptr<FollowedCount>;
#pragma db column("COUNT(*)")
                size_t count;
        };

#pragma db view object(Video) \
    query((?))
        struct UserVPlayCount
        {
                using ptr = std::shared_ptr<UserVPlayCount>;
#pragma db column("SUM(" + Video::_play_count + ")")
                size_t count;
        };
        // 定义用户的视频播放总数视图
#pragma db view object(Video)                                    \
    object(VideoLike : VideoLike::_video_id == Video::_video_id) \
        query((?))
        struct UserVLikeCount
        {
                using ptr = std::shared_ptr<UserVLikeCount>;
#pragma db column("COUNT(*)")
                size_t count;
        };

        struct UserCount
        {
                using ptr = std::shared_ptr<UserCount>;
                size_t followed_count = 0;
                size_t follower_count = 0;
                size_t vplay_count = 0;
                size_t vlike_count = 0;
        };

#pragma db view object(User) \
    query((?))
        struct UserPtr
        {
                using ptr = std::shared_ptr<UserPtr>;
                std::shared_ptr<User> user;
        };

#pragma db view object(User)                                                \
    object(UserIdentifyRole : UserIdentifyRole::_user_id == User::_user_id) \
        query((?))
        struct EmailIdentifyUser
        {
                using ptr = std::shared_ptr<EmailIdentifyUser>;
                std::shared_ptr<User> user;
        };

#define ASC_LIMIT_PAGE(page, size) \
        "order by order_field ASC LIMIT " + std::to_string(size) + " OFFSET " + std::to_string((page) * size)

#define DESC_LIMIT_PAGE(page, size) \
        "order by order_field DESC LIMIT " + std::to_string(size) + " OFFSET " + std::to_string((page) * size)
#pragma db view object(User)                                                \
    object(UserIdentifyRole : UserIdentifyRole::_user_id == User::_user_id) \
        query((?))
        struct StatusIdentifyUser
        {
                using ptr = std::shared_ptr<StatusIdentifyUser>;
                std::shared_ptr<User> user;
#pragma db column(UserIdentifyRole::_role_type)
                RoleType role_type;
#pragma db column(User::_id + "as order_field")
                size_t order_field;
        };

#pragma db view object(User)                                                \
    object(UserIdentifyRole : UserIdentifyRole::_user_id == User::_user_id) \
        query((?))
        struct StatusIdentifyUserCount
        {
                using ptr = std::shared_ptr<StatusIdentifyUserCount>;
#pragma db column("COUNT(*)")
                size_t count;
        };

        struct StatusIdentifyUserList
        {
                using ptr = std::shared_ptr<StatusIdentifyUserList>;
                std::vector<StatusIdentifyUser> list;
                size_t total = 0;
        };

        struct VerifyCode
        {
                using ptr = std::shared_ptr<VerifyCode>;
                std::string session_id;
                std::string code;
                std::string code_id;
        };

        // 定义用户的详细信息
        struct DetailUser
        {
                using ptr = std::shared_ptr<DetailUser>;
                User::ptr user;
                UserCount::ptr count;
                std::vector<UserIdentifyRole> uirs;
                std::optional<bool> isFollowing;
        };

// 视频分类标签关系设计
#pragma db object table("tbl_video_catgory_tag_meta")
        class VideoCatgoryTag
        {
        public:
                using ptr = std::shared_ptr<VideoCatgoryTag>;
                VideoCatgoryTag();

                VideoCatgoryTag(const std::string &video_id,
                                const unsigned int &catgory_id,
                                const unsigned int &tag_id);
                size_t id() const;
                std::string video_id() const;
                unsigned int catgory_id() const;
                unsigned int tag_id() const;

                void set_id(size_t id);
                void set_video_id(const std::string &video_id);
                void set_catgory_id(const unsigned int &catgory_id);
                void set_tag_id(const unsigned int &tag_id);

        private:
                friend class odb::access;
#pragma db id auto // 自增索引
                size_t _id;
#pragma db index type("VARCHAR(64)")
                std::string _video_id;
#pragma db index type("int")
                unsigned int _catgory_id;
#pragma db index type("int")
                unsigned int _tag_id;
        };

// 弹幕信息表映射类型设计
#pragma db object table("tbl_barrage_meta")
        class Barrage
        {
        public:
                using ptr = std::shared_ptr<Barrage>;
                Barrage();

                Barrage(const std::string &barrage_id,
                        const std::string &video_id,
                        const std::string &user_id,
                        const std::string &content,
                        const boost::posix_time::ptime &time);
                size_t id() const;
                std::string barrage_id() const;
                std::string video_id() const;
                std::string user_id() const;
                string content() const;
                boost::posix_time::ptime time() const;

                void set_id(size_t id);
                void set_barrage_id(const std::string &barrage_id);
                void set_video_id(const std::string &video_id);
                void set_user_id(const std::string &user_id);
                void set_content(const string &content);
                void set_time(const boost::posix_time::ptime &time);

        private:
                friend class odb::access;
#pragma db id auto
                size_t _id;
#pragma db unique type("VARCHAR(64)")
                std::string _barrage_id;
#pragma db index type("VARCHAR(64)")
                std::string _video_id;
#pragma db type("VARCHAR(64)")
                std::string _user_id;
#pragma db type("VARCHAR(256)")
                std::string _content;
#pragma db type("DATETIME")
                boost::posix_time::ptime _time;
        };

#pragma db view object(Video) \
    query((?))
        struct VideoPtr
        {
                using ptr = std::shared_ptr<VideoPtr>;
                std::shared_ptr<Video> video;
        };

#pragma db view object(Barrage) \
    query((?))
        struct BarragePtr
        {
                using ptr = std::shared_ptr<BarragePtr>;
                std::shared_ptr<Barrage> barrage;
        };

// 视频点赞总量统计结构
// 统计视频总数的结构 Query::VideLike::video_id == 'xxx'
#pragma db view object(VideoLike) \
    query((?))
        struct VideoLikeCount
        {
                using ptr = std::shared_ptr<VideoLikeCount>;
#pragma db column("COUNT(*)")
                size_t count;
        };

        // 视频播放总量统计结果
#pragma db view object(Video) \
    query((?))
        struct VideoPlayCount
        {
                using ptr = std::shared_ptr<VideoPlayCount>;
#pragma db column(Video::_play_count )
                size_t count;
        };

        // 获取主页视频ID列表，根据时间机型排序，分页获取视频Id ： 视频必须是审核通过状态
        //      同时按照视频的上传时间降序排序
#pragma db view object(Video) \
        query((?))
        struct VideoMainIdList{
                using ptr = std::shared_ptr<VideoMainIdList>;
                #pragma db column(Video::_video_id)
                std::string video_id;
                #pragma db column(Video::_upload_time + " as order_field")
                boost::posix_time::ptime order_field;
        };

        // 获取用户视频列表，根据播放量进行排序，分页获取视频Id列表
        // query: Query::Video::uploader_uid == 'xxx' ordered by order_field limit size offset page*size
        #pragma db view object(Video) \
        query((?))
        struct VideoUserPlayList{
                using ptr = std::shared_ptr<VideoUserPlayList>;
                #pragma db column(Video::_video_id)
                std::string video_id;
                #pragma db column(Video::_play_count + " as order_field")
                size_t order_field;
        };
        // 获取分类视频Id列表 根据播放量进行排序 分页获取视频Id列表
        #pragma db view object (VideoCatgoryTag) \
        object(Video: Video::_video_id == VideoCatgoryTag::_video_id) \
        query((?))
        struct VideoCatgoryPlayList{
                using ptr = std::shared_ptr<VideoCatgoryPlayList>;
                #pragma db column(Video::_video_id)
                std::string video_id;
                #pragma db column(Video::_play_count + " as order_field")
                size_t order_field;
        };

        // 获取标签视频列表Id 根据播放量进行排序 对呢也获取视频Id列表
        #pragma db view object (VideoCatgoryTag) \
        object(Video:Video::_video_id == VideoCatgoryTag::_video_id) \
        query((?))
        struct VideoTagPlayList{
                using ptr = std::shared_ptr<VideoTagPlayList>;
                #pragma db column(Video::_video_id)     
                std::string video_id;
                #pragma db column(Video::_play_count + " as order_field")
                size_t order_field;
        };


        // 获取指定状态视频信息列表， 根据上传时间进行排序 分页获取视频Id列表
        // query Quety::Video::status == 'xxx' ordered by order_field limit size offset page*size
        #pragma db view object(Video) \
        query((?))
        struct VideoStatusIdList{
                using ptr = std::shared_ptr<VideoStatusIdList>;
               std::shared_ptr<Video> video;
                #pragma db column(Video::_upload_time + " as order_field")
                boost::posix_time::ptime order_field;
        };

        // 获取指定状态的视频总量
        // query Query::Video::status === "xxx";
        #pragma db view object(Video)\
        query((?))
        struct VideoStatusCount{
                using ptr = std::shared_ptr<VideoStatusCount>;
                #pragma db column("COUNT(*)")
                size_t count;
        };


        // 指定视频状态信息的整合结构
        struct StatusVideoList{
                using ptr = std::shared_ptr<StatusVideoList>;
                std::vector<Video::ptr> videos;
                size_t total = 0;
        };
       

        struct VideoCount{
                using ptr = std::shared_ptr<VideoCount>;
                size_t play_count = 0;
                size_t like_count = 0;  
        };
}
