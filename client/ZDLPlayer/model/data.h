#ifndef DATA_H
#define DATA_H
#include <QList>
#include <QString>
#include <QHash>
#include <QJsonObject>
#include "../util.h"
#include <QtAlgorithms>
// 该文件中，定义程序中各种数据对应的数据结构

namespace model
{

/////////////////////////////////////////////////
/// 分类和标签
/////////////////////////////////////////////////
class KindAndTag
{
public:
    KindAndTag();

    // 获取所有的分类
    const QList<QString> getAllKinds() const;

    // 获取某个分类下所有的标签
    const QHash<QString, int> getTagsByKind(const QString &kind) const;

    // 获取kind对应的id
    int getKindId(const QString &kind) const;

    // 获取tag对应的id
    int getTagId(const QString &kind, const QString &tag) const;

private:
    QHash<QString, int> kindIds;
    // 分类-标签s  k-v
    QHash<QString, QHash<QString, int>> tagIds;
    static int id;
};


/////////////////////////////////////////////////
/// 视频信息的结构
/////////////////////////////////////////////////
///
// 视频状态
enum VideoStatus{
    noStatus = 0,   // 无状态
    waitForChecking,    // 待审核
    putAway,  // 审核上架 or 通过
    reject, // 审核驳回
    discard // 已下架
};

class VideoInfo{
public:
    QString videoId;    // 视频Id
    QString userId; // 上传用户 Id
    QString userAvatarId;   // 上传视频用户头像 Id
    QString nickName;   // 用户昵称
    QString videoFileId;    // 视频文件ID
    QString photoFileId;    // 视频封面ID
    int64_t likeCount;  // 点赞量
    int64_t playCount;  // 播放量
    int64_t videoSize;  // 视频的大小
    QString videoDesc;// 视频描述
    int64_t videoDuration; // 视频的持续时间
    QString videoUpTime; // 视频上传时间
    QString videoTitle; //视频的标题
    int videoStatus; // 视频状态
    QString checkerId; // 审核者状态
    QString checkerName; // 审核者昵称
    QString checkerAvatar; //审核者用户头像
    // 通过将json独享转换为视频信息
    void loadVideoInfo(const QJsonObject& videoInfoJson);
    // 重载==
    bool operator==(const VideoInfo& videoInfo){
        return videoId == videoInfo.videoId;
    }
};

/////////////////////////////////////////////////
/// 视频列表
/////////////////////////////////////////////////
///
struct VideoList{

    VideoList();

    // 设置 和 获取视频的列表页号
    void setPageIndex(int pageIndex);
    int getPageIndex() const ;

    // 获取视频列表中的实际的视频个数
    int getVideoCount() const;
    // 获取或设置满足某些条件下的所有视频的个数
    void setVideoTotalCount(int videoTotalCount);
    int getVideoTotalCount() const ;
    // 往视频列表中添加视频
    void addVideo(const VideoInfo& videoInfo);
    // 获取所有视频列表的信息
    const QList<VideoInfo>& getVideoList() const ;

    // 清空视频列表
    void clearVideoList();

    // 新增视频播放数
    void incrementPlayNum(const QString& videoId);
    void updateLikeNumber(const QString& videoId, int64_t likeCount);

    // 修改视频的状态
    void updateVideoCheckInfo(const QString& videoId, VideoStatus videoStatus, const QString& checkerName,
                         const QString& checkerId, const QString& checkerAvatar);

    QList<VideoInfo> videoInfos; // 目前从服务器上获取的道德符合要求的视频
    int pageIndex;  //页号
    int64_t videoTotalCount;    // 该条件下包含所有视频的总数
    const static int PAGE_COUNT = 20; // 默认一页中包含的视频个数
};

/////////////////////////////////////////////////
/// 弹幕信息
/////////////////////////////////////////////////
///
struct BarrageInfo{
public:
    QString barrageId;
    QString userId;
    int64_t playTime;
    QString text;

    void loadBarrageInfo(const QJsonObject&);
};


/////////////////////////////////////////////////
/// 用户信息的结构
/////////////////////////////////////////////////
///
///
/// 角色类型
enum RoleType{
    SupperAdmin = 1,
    Admin,
    User,
    TempUser
};
// 身份类型
enum indentityType{
    CUser = 1,  // C端用户
    BUser   // B段用户
};

// 管理员状态
enum AdminStatus{
    noAdminStatus, enable, disable
};

struct UserInfo{
public:
    QString userId;
    QString email;
    QString nickName;
    QList<int> roleType;    // 角色类型， 普通用户， 普通管理员， 超级管理员， 临时用户
    QList<int> identityType; // 身份类型： B端用户 C端用户
    int64_t likeCount;  // 点赞量
    int64_t playCount;  //播放量
    int64_t followedCount;// 关注数
    int64_t followerCount;// 粉丝数
    int userStatus; // 用户状态：管理员用户需要用到
    bool isFollwoing; // 是否被关注： 主要在其他的用户信息下会用到这样的数据
    QString userMemo;   // 用户备注信息：新增管理员时需要！！
    QString userCTime; // 用户的创建时间
    QString avatarFileId;   // 用户头像Id

    // 保存用户头像，该字段不需要发送给服务器，只要客户端自己使用
    QByteArray userAvatarData;

    // 还需要提供一个方法，将 json转化为 UserInfo对象
    void loadUserInfo(const QJsonObject& userInfoJson);

    // 检测用户是否为B端用户
    bool isBUser() const;
    // 检测用户是否为临时用户
    bool isTempUser() const;
    // 构建临时用户信息
    void buildTempUserInfo();
    // 检测用户是否被禁用
    bool isAdminDisable() const;
};
/////////////////////////////////////////////////
/// 上传视频时描述信息
/////////////////////////////////////////////////
///
///
struct videoDesc{
    QString videoFileId;
    QString photoFileId;
    QString videoTitle;
    QString videoDesc;
    QString kind;
    QList<QString> tags;
    int32_t duration;
};
/////////////////////////////////////////////////
/// 管理员信息结构
/////////////////////////////////////////////////
///
///
struct AdminInfo{
    QString userId;
    QString nickname;
    RoleType roleType;
    QString email;
    AdminStatus userStatus;
    QString userMemo;
    // 还在管理员信息
    void loadAdminInfo(const QJsonObject& adminJson);
};
class AdminList{
public:
    // 添加管理员
    void addAdminInfo(const AdminInfo& adminInfo);
    // 设置管理员状态
    void setAdminStatus(const QString& userId, AdminStatus adminStatus);
    QHash<QString, AdminInfo> adminInfos;
    int64_t totalCount = 0;
    const static int PAGE_COUNT = 20; // 默认在一个页面显示多少个视频·
};
}
#endif // DATA_H
