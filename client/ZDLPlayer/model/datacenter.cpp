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


DataCenter::DataCenter(QObject *parent)
    : QObject{parent},
    httpClient(this)
{

}

}
