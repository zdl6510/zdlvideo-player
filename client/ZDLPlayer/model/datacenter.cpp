#include "datacenter.h"
#include "../netclient/network.h"

namespace model {

DataCenter* DataCenter::instance = nullptr;
DataCenter *DataCenter::getInstance()
{
    if (nullptr == instance)
    {
        instance = new DataCenter();
    }
    return instance;
}

const KindAndTag *DataCenter::getKindAndTagClassPtr()
{
    if (nullptr == kindAndTag)
    {
        kindAndTag = new KindAndTag();
    }
    return kindAndTag;
}

DataCenter::~DataCenter()
{
    delete kindAndTag;
}

void model::DataCenter::setSessionId(const QString sessionId)
{
    loginSessionId = sessionId;
}

const QString &model::DataCenter::getLoginSessionId() const
{
    return loginSessionId;
}

VideoList *model::DataCenter::getVideoListPtr()
{
    if (videoListPtr == nullptr)
    {
        videoListPtr = new VideoList();
    }

    return videoListPtr;
}

void model::DataCenter::setVideoListPtr(QJsonObject &videoListJsonObject)
{
    getVideoListPtr();

    auto videoListArray = videoListJsonObject["videoList"].toArray();
    //解析单个视频的信息，保存在视频的列表中
    for (int i = 0; i < videoListArray.size(); i++)
    {
        QJsonObject videoInfoObj = videoListArray[i].toObject();
        VideoInfo videoInfo;
        videoInfo.loadVideoInfo(videoInfoObj);


        videoListPtr->addVideo(videoInfo);
    }
    videoListPtr->setVideoTotalCount(videoListJsonObject["totalCount"].toInteger());
}

const QString &DataCenter::getServiceUrl()const
{
    return serviceUrl;
}

void model::DataCenter::helloAsync()
{
    httpClient.hello();
}

void model::DataCenter::pingAsync()
{
    httpClient.ping();
}

void model::DataCenter::loginTempUserAsync()
{
    httpClient.loginTempUser();
}

void model::DataCenter::getAllVideoListAsync()
{
    httpClient.getAllVideoList();
}

void model::DataCenter::getAllVideolistInKindAsync(int kind)
{
    httpClient.getAllVideolistInKind(kind);
}

void model::DataCenter::getAllVideolistInTagAsync(int tag)
{
    httpClient.getAllVideolistInTag(tag);
}

void model::DataCenter::getAllVideolistSearchAsync(const QString &searchText)
{
    httpClient.getAllVideolistSearch(searchText);
}

void model::DataCenter::downLoadPhotoAsync(const QString &photoFileId)
{
    httpClient.downLoadPhoto(photoFileId);
}

void DataCenter::downLoadVideoAsync(const QString &videoFileId)
{
    httpClient.downloadVideo(videoFileId);
}

 QHash<int64_t, QList<BarrageInfo> > &DataCenter::getBarrageData()
{
     // printHash(barrages);
    return barrages;
}

void DataCenter::setBarrageData(const QJsonArray &barrageArray)
{
    // 清空之前弹幕的数据，
    barrages.clear();
    // 解析出单个弹幕数据
    QList<BarrageInfo> timeBarrages;
    for (int i = 0; i < barrageArray.size(); i++)
    {
        QJsonObject barrageObj = barrageArray[i].toObject();
        QJsonDocument doc(barrageObj);


        BarrageInfo barrageInfo;
        barrageInfo.loadBarrageInfo(barrageObj);
        // 注意 timeBarrages 内部存放的是相同时间点的所有弹幕数据

        if (!timeBarrages.isEmpty() && timeBarrages[0].playTime != barrageInfo.playTime)
        {
            // 该条弹幕的当前时间下的第一条信息
            // 此时应该将上一个时间点的弹幕信息保存起来，然后处理新的弹幕数据
            barrages[timeBarrages[0].playTime].append(timeBarrages);
            timeBarrages.clear();
        }
        timeBarrages.append(barrageInfo);
    }
    // 最后的时间点的弹幕数据没有被添加到barrages里面
    if (!timeBarrages.isEmpty())
    {
        barrages[timeBarrages[0].playTime] = timeBarrages;
    }
    // printBarrages();

}

void model::DataCenter::getVideoBarrageAsync(const QString &videoId)
{
    httpClient.getVideoBarrage(videoId);
}

void DataCenter::setPlayNumberAsync(const QString &videoId)
{
    httpClient.setPlayNum(videoId);
}

void model::DataCenter::getIsLikeAsync(const QString &videoId)
{
    httpClient.getIsLike(videoId);
}

void model::DataCenter::setLikeNumAsync(const QString &videoId)
{
    httpClient.setLikeNum(videoId);
}

void DataCenter::loadBarrageAsync(const QString &videoId, const BarrageInfo &barrageInfo)
{
    httpClient.loadBarrage(videoId, barrageInfo);
}

void model::DataCenter::getMyselfInfoAsync()
{
    httpClient.getUserInfo("");
}

void model::DataCenter::getOtherUserInfoAsync(const QString &userId)
{
    httpClient.getUserInfo(userId);
}

void model::DataCenter::setMyselfInfo(const QJsonObject &myselfJson)
{
    if (!this->myselfInfo){
        this->myselfInfo = new UserInfo();
    }
    myselfInfo->loadUserInfo(myselfJson);
}

const UserInfo *model::DataCenter::getMyselfInfo() const
{
    return myselfInfo;
}

void model::DataCenter::setOtherUserInfo(const QJsonObject &otherJson)
{
    if (!this->otherUserInfo){
        this->otherUserInfo = new UserInfo();
    }
    otherUserInfo->loadUserInfo(otherJson);
}

const UserInfo *model::DataCenter::getOtherInfo() const
{
    return otherUserInfo;
}

DataCenter::DataCenter(QObject *parent)
    : QObject{parent},
    httpClient(this)
{

}

}
