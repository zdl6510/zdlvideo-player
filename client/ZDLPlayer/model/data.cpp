#include "data.h"
#include <QJsonArray>

namespace model {
int KindAndTag::id = 10000;

KindAndTag::KindAndTag()
{
    // 构建分类和id
    QList<QString> kinds = {"历史", "美食", "游戏", "科技", "运动", "动物", "旅行", "电影"};
    for(auto& kind : kinds){
        kindIds.insert(kind, id++);
    }

    // 构建标签和id
    QHash<QString, QList<QString>> kindTags = {
                                               {"历史", {"中国史", "世界史", "历史人物", "艺术", "文化", "奇闻"}},
                                               {"美食", {"美食测评", "美食制作", "美食攻略", "美食记录", "探店", "水果", "海鲜"}},
                                               {"游戏", {"游戏攻略", "单机游戏", "电子竞技", "手机游戏", "网络游戏", "游戏赛事", "桌游棋牌"}},
                                               {"科技", {"数码", "软件应用", "智能家居", "手机", "电脑", "人工智能", "基础建设"}},
                                               {"运动", {"篮球", "足球", "乒乓球", "羽毛球", "健身", "竞技体育", "运动装备"}},
                                               {"动物", {"喵星人", "汪星人", "宠物知识", "动物资讯", "野生动物", "动物世界", "萌宠"}},
                                               {"旅行", {"旅游攻略", "旅行Vlog", "自驾游", "交通", "环球旅行", "露营", "野外生存"}},
                                               {"电影", {"电影解说", "电影推荐", "电影剪辑", "搞笑", "吐槽", "悬疑", "经典"}}};
    for(auto& kind : kinds){
        // 获取kind对应的所有标签
        QList<QString>& tags = kindTags[kind];

        // QHash<QString, QHash<QString, int> tagIds;
        QHash<QString, int> tagIdOfKind;
        for(auto& tag : tags){
            tagIdOfKind.insert(tag, id++);
        }

        tagIds.insert(kind, tagIdOfKind);
    }
}

const QList<QString> KindAndTag::getAllKinds() const
{
    return kindIds.keys();
}

const QHash<QString, int> KindAndTag::getTagsByKind(const QString &kind) const
{
    return tagIds[kind];
}

int KindAndTag::getKindId(const QString &kind) const
{
    return kindIds[kind];
}

int KindAndTag::getTagId(const QString &kind, const QString &tag) const
{
    return tagIds[kind][tag];
}
/////////////////////////////////////////////////
/// 视频信息的结构
/////////////////////////////////////////////////
///

void VideoInfo::loadVideoInfo(const QJsonObject &videoInfoJson)
{
    videoId =       videoInfoJson["videoId"].toString();    // 视频Id
    userId =        videoInfoJson["userId"].toString(); // 上传用户 Id
    userAvatarId =  videoInfoJson["userAvatarId"].toString();   // 上传视频用户头像 Id
    nickName =      videoInfoJson["nickname"].toString();   // 用户昵称
    videoFileId =   videoInfoJson["videoFileId"].toString();    // 视频文件ID
    photoFileId =   videoInfoJson["photoFileId"].toString();    // 视频封面ID
    likeCount =     videoInfoJson["likeCount"].toInteger();           // 点赞量
    playCount =     videoInfoJson["playCount"].toInteger();   // 播放量
    videoSize =     videoInfoJson["videoSize"].toInteger();  // 视频的大小
    videoDesc =     videoInfoJson["videoDesc"].toString();// 视频描述
    videoDuration = videoInfoJson["videoDuration"].toInt();  // 视频的持续时间
    videoUpTime =   videoInfoJson["videoUpTime"].toString(); // 视频上传时间
    videoTitle =    videoInfoJson["videoTitle"].toString(); //视频的标题
    videoStatus = videoInfoJson["videoStatus"].toInteger();// 视频状态
    checkerId = videoInfoJson["checkerId"].toString(); // 审核者状态
    checkerName = videoInfoJson["checkerName"].toString(); // 审核者昵称
    checkerAvatar = videoInfoJson["checkerAvatar"].toString(); //审核者用户头像
}

/////////////////////////////////////////////////
/// 视频列表
/////////////////////////////////////////////////
///
VideoList::VideoList():
    pageIndex(1),
    videoTotalCount(0)
{

}

void VideoList::setPageIndex(int pageIndex)
{
    this->pageIndex = pageIndex;
}

int VideoList::getPageIndex() const
{
    return pageIndex;
}

int VideoList::getVideoCount() const
{
    return videoInfos.size();
}

void VideoList::setVideoTotalCount(int videoTotalCount)
{
    this->videoTotalCount = videoTotalCount;
}

int VideoList::getVideoTotalCount() const
{
    return videoTotalCount;
}

void VideoList::addVideo(const VideoInfo &videoInfo)
{
    videoInfos.emplaceBack(videoInfo);
}

const QList<VideoInfo> &VideoList::getVideoList() const
{
    return videoInfos;
}

void VideoList::clearVideoList()
{
    videoInfos.clear();
    pageIndex = 1;
    videoTotalCount = 0;
}

void VideoList::incrementPlayNum(const QString &videoId)
{
    auto video = std::find_if(videoInfos.begin(), videoInfos.end(), [videoId](VideoInfo& videoInfo){
        return videoInfo.videoId == videoId;
    });
    if (video == videoInfos.end()) {
        LOG() << "不存在需要更新的视频";
        return ;
    }
    video->playCount++;
}

void VideoList::updateLikeNumber(const QString &videoId, int64_t likeCount)
{
    auto video = std::find_if(videoInfos.begin(), videoInfos.end(), [videoId](const VideoInfo& video){
        return videoId == video.videoId;
    });
    if (video == videoInfos.end()){
        LOG() << "没有找到ID = " << videoId << "的视频";
        return ;
    }
    video->likeCount = likeCount;
}

void VideoList::updateVideoCheckInfo(const QString &videoId, VideoStatus videoStatus, const QString &nickName, const QString &checkerId, const QString &checkerAvatar)
{
    auto video = std::find_if(videoInfos.begin(), videoInfos.end(), [videoId](const VideoInfo& video){
        return videoId == video.videoId;
    });
    if (video == videoInfos.end()){
        LOG() << "没有找到ID = " << videoId << "的视频";
        return ;
    }
    video->videoStatus = videoStatus;
    video->checkerName = nickName;
    video->checkerId = checkerId;
    video->checkerAvatar = checkerAvatar;

}
/////////////////////////////////////////////////
/// 弹幕信息
/////////////////////////////////////////////////
///
void BarrageInfo::loadBarrageInfo(const QJsonObject &barrageJson)
{
    barrageId = barrageJson["barrageId"].toString();
    userId = barrageJson["userId"].toString();
    playTime = barrageJson["barrageTime"].toInteger();
    text = barrageJson["barrageContent"].toString();

}
/////////////////////////////////////////////////
/// 用户信息
/////////////////////////////////////////////////
///
void UserInfo::loadUserInfo(const QJsonObject &userInfoJson)
{
    userId  = userInfoJson["userId"].toString();
    email = userInfoJson["email"].toString();
    nickName = userInfoJson["nickname"].toString();
    auto roleTypeArray = userInfoJson["roleType"].toArray();
    roleType.clear();
        for (int i = 0; i < roleTypeArray.size(); i++)
    {
        roleType.append(roleTypeArray[i].toInt());
    }
    // 角色类型， 普通用户， 普通管理员， 超级管理员， 临时用户
    auto identityTypeArray = userInfoJson["identifyType"].toArray();
    identityType.clear();
    for (int i = 0; i < identityTypeArray.size(); i++)
    {
        identityType.append(identityTypeArray[i].toInt());
    }
     // 身份类型： B端用户 C端用户
    likeCount =userInfoJson["likeCount"].toInteger() ;  // 点赞量
    playCount = userInfoJson["playCount"].toInteger();  //播放量
    followedCount = userInfoJson["followedCount"].toInteger();// 关注数
    followerCount = userInfoJson["followerCount"].toInteger();// 粉丝数
    userStatus = userInfoJson["userStatus"].toInt(); // 用户状态：管理员用户需要用到
    isFollwoing = userInfoJson["isFollowing"].toBool(); // 是否被关注： 主要在其他的用户信息下会用到这样的数据
    userMemo = userInfoJson["userMemo"].toString();   // 用户备注信息：新增管理员时需要！！
    userCTime = userInfoJson["userCTime"].toString();   // 用户创建的我
    avatarFileId = userInfoJson["avatarFileId"].toString();   // 用户头像Id
}

bool UserInfo::isBUser() const
{
    for (auto& role : identityType){
        if (role == BUser)
        {
            return true;
        }
    }
    return false;
}

bool UserInfo::isTempUser() const
{
    for (auto role : roleType){
        if (role == TempUser)
        {
            return true;
        }
    }
    return false;
}

void UserInfo::buildTempUserInfo()
{
    userId = "";
    email = 0;
    nickName = "临时用户";
    // roleType.append(TempUser);    // 角色类型， 普通用户， 普通管理员， 超级管理员， 临时用户
    roleType.clear();
    roleType.append(TempUser);
    identityType.clear();
    identityType.append(CUser); // 身份类型： B端用户 C端用户
    likeCount = 0;  // 点赞量
    playCount = 0;  //播放量
    followedCount = 0;// 关注数
    followerCount = 0;// 粉丝数
    userStatus = 1; // 用户状态：管理员用户需要用到
    isFollwoing = false; // 是否被关注： 主要在其他的用户信息下会用到这样的数据
    userMemo = "";   // 用户备注信息：新增管理员时需要！！
    userCTime = ""; // 用户的创建时间
    avatarFileId = "";   // 用户头像Id
}

bool UserInfo::isAdminDisable() const
{
    return AdminStatus::disable == userStatus;
}

void AdminInfo::loadAdminInfo(const QJsonObject &adminJson)
{
    userId = adminJson["userId"].toString();
    nickname = adminJson["nickname"].toString();
    roleType = static_cast<RoleType>(adminJson["roleType"].toInt());
    email = adminJson["email"].toString();
    userStatus = static_cast<AdminStatus>(adminJson["userStatus"].toInt());
    userMemo = adminJson["userMemo"].toString();
}

void AdminList::addAdminInfo(const AdminInfo &adminInfo)
{
    adminInfos.append(adminInfo);
}

void AdminList::setAdminStatus(const QString &userId, AdminStatus adminStatus)
{
    auto aimAdmin = std::find_if(adminInfos.begin(), adminInfos.end(), [&](auto& x){
        return x.userId == userId;
    });
}


}
