#include <QNetworkReply>
#include "network.h"
#include <QNetworkRequest>
#include <QJsonObject>
#include "../model/DataCenter.h"
#include <QStandardPaths>

namespace network{

NetClient::NetClient(model::DataCenter *DataCenter):
    dataCenter(DataCenter),
    HTTP_URL(DataCenter->getServiceUrl())
{
}

void NetClient::setHTTPURL(const QString &http_url)
{
    HTTP_URL = http_url;
}

/*
 * 请求 url post
 * {
 *
 * }
*/

void NetClient::hello()
{
    // 1. 构造请求
    // 请求体和请求的头部信息
    QJsonObject reqBody;


    // 2. 发送请求
    auto httpReply = sendHttpRequest("/hello", reqBody);
    // 3. 异步的发送请求
    // post 方法执行完成之后立马返回，但是此时并不一定立马收到服务器的响应
    // 当客户端收到服务端的响应时，qnetworkreply 会发出finished的信号
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        bool ok = false;
        QString reason;
        QJsonObject replyObj = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "hello相应出错, 错误原因 " << reason;
            return ;
        }
        auto userData = replyObj["data"].toObject();
        LOG() << userData["hello"].toString();
        // e. 通过界面做一些数据的展示处理(根据发送的请求来确定是否需要界面的显示)
        emit dataCenter->helloDone();
    });

}
/*
 *
 *请求 url post /ping
 *{
 *  request : 1234
 *}
/*{
         *  errorCode : 0,
         *  errorMsg : "",
         *  data{
         *      hello : world
         *  }
         * }
         *
         */
void NetClient::ping()
{
    // 1. 构造ping请求
    // 请求体和请求头部信息
    QJsonObject reqBody;

    // 2. 发送ping请求

    auto httpReply = sendHttpRequest("/ping", reqBody);
    // 3. 异步的发送请求
    // post 方法执行完成之后立马返回，但是此时并不一定立马收到服务器的响应
    // 当客户端收到服务端的响应时，qnetworkreply 会发出finished的信号
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "ping响应出错, 错误原因 " << reason;
            return ;
        }
        // 解析相应服务器的具体数据
        auto userData = replyObj["data"].toObject();
        LOG() << userData["ping"].toString();// 3. 异步处理 ping请求的响应

        // 在需要对界面进行操作的时候，我们可以直接的发射信号
        emit dataCenter->pingDone();
    });
}

void NetClient::loginTempUser()
{
    // 构造请求体
    QJsonObject reqBody;

    // 发送请求
    auto httpReply = sendHttpRequest("/HttpService/tempLogin", reqBody);

    // 3.异步请求 临时登录响应
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "临时登录响应错误, 错误原因 " << reason;
            return ;
        }
        // 解析相应服务器的具体数据
        QJsonObject resultObj = replyObj["result"].toObject();
        dataCenter->setSessionId(resultObj["sessionId"].toString());
        LOG() << "tempLogin 成功, requestId = " << replyObj["requestId"].toString();
        // 在需要对界面进行操作的时候，我们可以直接的发射信号
        emit dataCenter->loginTempUserDone();
    });
}

void NetClient::getAllVideoList()
{
    // 1. 构造请求体
    auto videoListPtr = dataCenter->getVideoListPtr();
    QJsonObject reqBody;

    /*

    sessionId : string
    pageIndex : 0
    pageCount : 0
    */
    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["PageIndex"] = videoListPtr->getPageIndex();
    reqBody["pageCount"] = model::VideoList::PAGE_COUNT;
    videoListPtr->setPageIndex(videoListPtr->getPageIndex() + 1);
    // LOG() << reqBody;
    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/allVideoList", reqBody);

    // 3.异步请求 临时登录响应
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "allVideoList, 错误原因 " << reason;
            return ;
        }
        // 解析相应服务器的具体数据
        QJsonObject resultObj = replyObj["result"].toObject();
        // LOG() << resultObj;
        // 将获取到的视频信息保存到视频列表中
        dataCenter->setVideoListPtr(resultObj);
        // 在需要对界面进行操作的时候，我们可以直接的发射信号
        emit dataCenter->getAllVideoListDone();
        LOG() << "/HttpService/allVideoList 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::getAllVideolistInKind(int kind)
{
    auto videoListPtr = dataCenter->getVideoListPtr();
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["PageIndex"] = videoListPtr->getPageIndex();
    reqBody["pageCount"] = model::VideoList::PAGE_COUNT;
    // videotypeid
    reqBody["videoTypeId"] = kind;

    videoListPtr->setPageIndex(videoListPtr->getPageIndex() + 1);

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/typeVideoList", reqBody);

    // 3.异步请求 临时登录响应
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "typeVideoList, 错误原因 " << reason;
            return ;
        }
        // 解析相应服务器的具体数据
        QJsonObject resultObj = replyObj["result"].toObject();
        // 将获取到的视频信息保存到视频列表中
        dataCenter->setVideoListPtr(resultObj);
        // 在需要对界面进行操作的时候，我们可以直接的发射信号
        emit dataCenter->getAllVideolistInKindDone();
        LOG() << "/HttpService/typeVideoList 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::getAllVideolistInTag(int tag)
{
    auto videoListPtr = dataCenter->getVideoListPtr();
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["PageIndex"] = videoListPtr->getPageIndex();
    reqBody["pageCount"] = model::VideoList::PAGE_COUNT;
    // videotypeid
    reqBody["videoTagId"] = tag;

    videoListPtr->setPageIndex(videoListPtr->getPageIndex() + 1);

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/tagVideoList", reqBody);

    // 3.异步请求 临时登录响应
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "tagVideoList, 错误原因 " << reason;
            return ;
        }
        // 解析相应服务器的具体数据
        QJsonObject resultObj = replyObj["result"].toObject();
        // 将获取到的视频信息保存到视频列表中
        dataCenter->setVideoListPtr(resultObj);
        // 在需要对界面进行操作的时候，我们可以直接的发射信号
        emit dataCenter->getAllVideolistInTagDone();
        LOG() << "/HttpService/tagVideoList 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::getAllVideolistSearch(const QString &searchText)
{
    auto videoListPtr = dataCenter->getVideoListPtr();
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["PageIndex"] = videoListPtr->getPageIndex();
    reqBody["pageCount"] = model::VideoList::PAGE_COUNT;
    // videotypeid
    reqBody["searchKey"] = searchText;

    videoListPtr->setPageIndex(videoListPtr->getPageIndex() + 1);

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/keyVideoList", reqBody);

    // 3.异步请求 临时登录响应
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "keyVideoList, 错误原因 " << reason;
            return ;
        }
        // 解析相应服务器的具体数据
        QJsonObject resultObj = replyObj["result"].toObject();
        // 将获取到的视频信息保存到视频列表中
        dataCenter->setVideoListPtr(resultObj);
        // 在需要对界面进行操作的时候，我们可以直接的发射信号
        emit dataCenter->getAllVideolistSearchDone();
        LOG() << "/HttpService/keyVideoList 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::downLoadPhoto(const QString &photoFileId)
{
    // 1. 构造请求
    QString queryString;
    queryString += "requestId=";
    queryString += makeRquestID();
    queryString += "&";
    queryString += "sessionId=";
    queryString += dataCenter->getLoginSessionId();
    queryString += "&";
    queryString += "fileId=";
    queryString += photoFileId;

    // 2. 发送请求
    QNetworkRequest httpReq;
    httpReq.setUrl(HTTP_URL + "/HttpService/downloadPhoto?" + queryString);
    QNetworkReply* httpReply = httpClient.get(httpReq);
    // 3. 处理响应请求
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 判定http层面是否出错
        if (httpReply->error() != QNetworkReply::NoError)
        {
            LOG() << httpReply->errorString();
            httpReply->deleteLater();
            return ;
        }

        // 获取图片数据
        QByteArray imageData = httpReply->readAll();
        emit dataCenter->downLoadPhotoDone(photoFileId, imageData);
        httpReply->deleteLater();
        // LOG() << "downloadPhotoDone: 下载完成，请求图片的ID: " << photoFileId;
    });
}

void NetClient::uploadPhoto(const QByteArray &photoData,  QWidget* whichPage)
{
    // 1. 构造请求
    QString queryString;
    queryString += "requestId=";
    queryString += makeRquestID();
    queryString += "&";
    queryString += "sessionId=";
    queryString += dataCenter->getLoginSessionId();

    // 2. 发送请求
    QNetworkRequest httpReq;
    auto url = HTTP_URL + "/HttpService/uploadPhoto?" + queryString;
    httpReq.setUrl(url);
    // 现在需要传送的是二进制字节流
    httpReq.setHeader(QNetworkRequest::ContentTypeHeader, "application/octet-stream");
    QNetworkReply* httpReply = httpClient.post(httpReq, photoData);
    // 3. 处理响应请求
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // a. 解析http响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj = handleHttpResponse(httpReply, ok, reason);
        // b. 判定响应是否出错
        if (!ok){

            LOG ( ) << "uploadPhoto 请求出错，reason = " << reason;
            return ;
        }
        const QString &requestId = replyObj["requestId"].toString();
        QJsonObject resultJson = replyObj["result"].toObject();
        const QString &fileId = resultJson["fileId"].toString();

        emit dataCenter->uploadPhotoDone(fileId, whichPage);
        LOG() << "uploadPhoto: 上传完成，requestId: " << requestId << ", fileId: " << fileId;
    });
}

void NetClient::downloadVideo(const QString &videoFileId)
{
    // 1. 构造请求
    QString queryString;

    queryString += "fileId=";
    queryString += videoFileId;

    // 2. 发送请求
    QNetworkRequest httpReq;
    httpReq.setUrl(HTTP_URL + "/HttpService/downloadVideo?" + queryString);
    QNetworkReply* httpReply = httpClient.get(httpReq);
    // 3. 处理响应请求
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 判定http层面是否出错
        if (httpReply->error() != QNetworkReply::NoError)
        {
            LOG() << httpReply->errorString();
            httpReply->deleteLater();
            return ;
        }

        // 获取m3u8文件数据
        // 从服务器上下载保存在本地，将路径交给 mpv进行播放
        QByteArray m3u8Data = httpReply->readAll();
        QString m3u8FilePath = QStandardPaths::writableLocation(QStandardPaths::TempLocation);
        m3u8FilePath += "/";
        m3u8FilePath += videoFileId;
        m3u8FilePath += ".m3u8";
        LOG() << m3u8FilePath;

        writeByteArrayToFile(m3u8FilePath ,m3u8Data);
        emit dataCenter->downLoadVideoDone(m3u8FilePath, videoFileId);
        httpReply->deleteLater();
        LOG() << "downloadVideo: 下载完成，请求视频文件的ID: " << videoFileId;
    });
}

void NetClient::getVideoBarrage(const QString &videoId)
{
    // 1. 构造请求体
    QJsonObject reqBody;
    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["videoId"] = videoId;

    // 2. 发送请求
    QNetworkReply* httpReply = sendHttpRequest("/HttpService/getBarrage", reqBody);

    // 3. 异步处理getBarrage请求的响应
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // a. 解析Http响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj = handleHttpResponse(httpReply, ok, reason);

        // b. 判定响应是否出错
        if(!ok){
            LOG()<<"getBarrage 请求出错，reason = "<<reason;
            return;
        }

        // c. 解析响应体中服务端交给客户端的具体数据
        QJsonObject resultObj = replyObj["result"].toObject();
        // 将获取到的视频信息保存到视频列表
        dataCenter->setBarrageData(resultObj["barrageList"].toArray());

        // d. 统计界面显示视频信息
        emit dataCenter->getVideoBarrageDone(videoId);
        LOG()<<"getBarrage 成功, resquestId = "<<replyObj["requestId"].toString();
    });
}

void NetClient::setPlayNum(const QString &videoId)
{
    auto videoListPtr = dataCenter->getVideoListPtr();
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["videoId"] = videoId;


    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/setPlay", reqBody);

    // 3.异步请求 临时登录响应
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "setPlay, 错误原因 " << reason;
            return ;
        }
        LOG() << "/HttpService/setPlay 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::getIsLike(const QString &videoId)
{
    auto videoListPtr = dataCenter->getVideoListPtr();
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["videoId"] = videoId;


    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/judgeLike", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "judgeLike, 错误原因 " << reason;
            return ;
        }

        //发送信号通过界面更新
        auto resultJson = replyObj["result"].toObject();
        emit dataCenter->getIsLikeDone(videoId, resultJson["isLiked"].toBool());
        LOG() << "/HttpService/judgeLike 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::setLikeNum(const QString &videoId)
{
    auto videoListPtr = dataCenter->getVideoListPtr();
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["videoId"] = videoId;


    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/setLike", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "setLike, 错误原因 " << reason;
            return ;
        }

        //发送信号通过界面更新
        LOG() << "/HttpService/setLike 成功, requestId = " << replyObj["requestId"].toString();
    });
}

// newBarrage
void NetClient::loadBarrage(const QString &videoId, const model::BarrageInfo &barrageInfo)
{
    auto videoListPtr = dataCenter->getVideoListPtr();
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["videoId"] = videoId;

    // 构造弹幕信息
    QJsonObject barrageJson;
    barrageJson["barrageContent"] = barrageInfo.text;
    barrageJson["barrageTime"] = barrageInfo.playTime;
    reqBody["barrageInfo"] = barrageJson;

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/newBarrage", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "newBarrage, 错误原因 " << reason;
            return ;
        }

        //发送信号通过界面更新
        LOG() << "/HttpService/newBarrage 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::getUserInfo(const QString &userId)
{
    auto videoListPtr = dataCenter->getVideoListPtr();
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();

    if (userId.isEmpty()){
       // 获取的是他人的用户信息
        reqBody["userId"] = userId;
    }else{
        // 获取的是自己的用户信息
    }
    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/getUserInfo", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "getUserInfo, 错误原因 " << reason;
            return ;
        }

        // 将个人信息保存在 datacenter中
        QJsonObject resultJson = replyObj["result"].toObject();
        auto userInfoJson = resultJson["userInfo"].toObject();
        if (userId.isEmpty()){
            // 现在获取的是当前用户的信息
            dataCenter->setMyselfInfo(userInfoJson);
            emit dataCenter->getMyselfInfoDone();
        }else{
            dataCenter->setOtherUserInfo(userInfoJson);
            dataCenter->getOtherUserInfoDone();
        }
        LOG() << "/HttpService/getUserInfo 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::setAvatar(const QString& fileId)
{

    // 注意：修改用户的头像的 ID 之前，确保用户的头像已经上传服务器
    // 此时的fileId就是服务器返回的， 该图片的 Id

    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["fileId"] = fileId;

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/setAvatar", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "setAvatar, 错误原因 " << reason;
            return ;
        }

        // 将个人信息保存在 datacenter中
        dataCenter->setAvatar(fileId);
        // 发射信号 通知界面更新
        emit dataCenter->setAvatarDone();
        LOG() << "/HttpService/setAvatar 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::getUserVideoList(const QString &userId, int pageIndex ,const QString& whichPage)
{
    // 注意：修改用户的头像的 ID 之前，确保用户的头像已经上传服务器
    // 此时的fileId就是服务器返回的， 该图片的 Id

    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    if (userId.isEmpty()){
        LOG() << "获取当前用户的视频列表";
    }else{
        reqBody["userId"] = userId;
        LOG() << "获取" << userId << "用户自己的视频列表";
    }
    reqBody["pageIndex"] = pageIndex;
    reqBody["pageCount"] = model::VideoList::PAGE_COUNT;
    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/userVideoList", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "userVideoList, 错误原因 " << reason;
            return ;
        }
        // 将个人信息保存在 datacenter中
        // LOG() << replyObj;
        auto resultJson = replyObj["result"].toObject();
        if ("mypage" == whichPage){
            dataCenter->setUserVideoList(resultJson);
            // 发射信号 通知界面更新
            emit dataCenter->getUserVideoListDone(userId, whichPage);
            if (userId.isEmpty()){
                LOG() << "/HttpService/userVideoList 获取当前用户视频列表成功, requestId = " << replyObj["requestId"].toString();
            }else{
                LOG() << "/HttpService/userVideoList 获取其他用户视频列表成功, requestId = " << replyObj["requestId"].toString();
            }
        }else if ("checkpage" == whichPage){
            dataCenter->setStatusVideoList(resultJson);
            emit dataCenter->getUserVideoListDone(userId, whichPage);
            LOG() << "/HttpService/userVideoList 获取指定用户视频列表成功, requestId = " << replyObj["requestId"].toString();
        }


    });
}

void NetClient::deleteVideo(const QString &videoId)
{
    // 注意：修改用户的头像的 ID 之前，确保用户的头像已经上传服务器
    // 此时的fileId就是服务器返回的， 该图片的 Id

    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["videoId"] = videoId;

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/removeVideo", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "removeVideo, 错误原因 " << reason;
            return ;
        }

        // 发射信号 通知界面更新
        emit dataCenter->deleteVideoDone(videoId);
        LOG() << "/HttpService/removeVideo 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::newAttention(const QString &userId)
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["userId"] = userId;

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/newAttention", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "newAttention, 错误原因 " << reason;
            return ;
        }

        // 发射信号 通知界面更新
        emit dataCenter->newAttentionDone(userId);
        LOG() << "/HttpService/newAttention 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::delAttention(const QString &userId)
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["userId"] = userId;

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/delAttention", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "delAttention, 错误原因 " << reason;
            return ;
        }

        // 发射信号 通知界面更新，取消关注
        emit dataCenter->delAttentionDone(userId);
        LOG() << "/HttpService/delAttention 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::getAuthcode(const QString &email)
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["email"] = email;

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/getCode", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "getCode, 错误原因 " << reason;
            return ;
        }

        // 发射信号 通知界面更新验证码
        auto resultJson = replyObj["result"].toObject();
        QString authcodeId = resultJson["codeId"].toString();

        emit dataCenter->getAuthcodeDone(authcodeId);
        LOG() << "/HttpService/getCode 成功, requestId = " << replyObj["requestId"].toString();
    });
}
// 短信登录
void NetClient::loginWithEmail(const QString &email, const QString &authCode, const QString &authcodeId)
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["email"] = email;
    reqBody["verifyCode"] = authCode;
    reqBody["codeId"] = authcodeId;

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/vcodeLogin", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "vcodeLogin, 错误原因 " << reason;
            emit dataCenter->loginWithEmailFailed(reason);
            return ;
        }

        // 发射信号 通知界面更新验证码
        emit dataCenter->loginWithEmailDone();
        LOG() << "/HttpService/vcodeLogin 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::loginWithPasswd(const QString &userName, const QString &passwd)
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["username"] = userName;
    reqBody["password"] = passwd;

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/passwdLogin", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "passwdLogin, 错误原因 " << reason;
            emit dataCenter->loginWithPasswdFailed(reason);
            return ;
        }

        // 发射信号 通知界面更新验证码
        emit dataCenter->loginWithPasswdDone();
        LOG() << "/HttpService/passwdLogin 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::loginSeesion()
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/sessionLogin", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "sessionLogin, 错误原因 " << reason;
            emit dataCenter->loginSessionFailed(reason);
            return ;
        }

        // 发射信号 通知界面更新验证码
        auto resultJson = replyObj["result"].toObject ();
        bool isTemper = resultJson["isGuest"].toBool();
        emit dataCenter->loginSessionDone(isTemper);
        LOG() << "/HttpService/sessionLogin 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::logout()
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/logout", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "logout, 错误原因 " << reason;
            emit dataCenter->loginSessionFailed(reason);
            return ;
        }

        // 发射信号 通知界面更新验证码
        auto resultJson = replyObj["result"].toObject ();
        auto sessionId = resultJson["sessionId"].toString();
        dataCenter->setSessionId(sessionId);
        emit dataCenter->logoutDone();
        LOG() << "/HttpService/logout 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::setPasswd(const QString& passwd)
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["password"] = passwd;
    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/setPassword", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "setPassword, 错误原因 " << reason;
            emit dataCenter->loginSessionFailed(reason);
            return ;
        }

        emit dataCenter->setPasswdDone();
        LOG() << "/HttpService/setPassword 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::setNickname(const QString &nickname)
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["nickname"] = nickname;
    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/setNickname", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "setNickname, 错误原因 " << reason;
            emit dataCenter->loginSessionFailed(reason);
            return ;
        }

        emit dataCenter->setNicknameDone(nickname);
        LOG() << "/HttpService/setNickname 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::uploadVideoDesc(const model::videoDesc &videoDesc)
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();

    // 构造视频信息的 json对象
    QJsonObject videoInfoJson;
    videoInfoJson["videoFileId"] = videoDesc.videoFileId;
    videoInfoJson["photoFileId"] = videoDesc.photoFileId;
    videoInfoJson["videoTitle"] = videoDesc.videoTitle;
    videoInfoJson["duration"] = videoDesc.duration;
    videoInfoJson["videoDesc"] = videoDesc.videoDesc;
    auto kindAndTag = dataCenter->getKindAndTagClassPtr();
    if (!videoDesc.kind.isEmpty()){
        // 分类
        videoInfoJson["videoType"] = kindAndTag->getKindId(videoDesc.kind);
        // 标签 -- 联调时可能会出现问题
        QJsonArray tagsArray;
        for (auto& tag : videoDesc.tags){
            tagsArray.append(kindAndTag->getTagId(videoDesc.kind, tag));
        }

        videoInfoJson["videoTag"] = tagsArray;
    }
    reqBody["videoInfo"] = videoInfoJson;
    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/newVideo", reqBody);
    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "newVideo, 错误原因 " << reason;
            emit dataCenter->loginSessionFailed(reason);
            return ;
        }

        emit dataCenter->uploadVideoDescDone();
        LOG() << "/HttpService/newVideo 成功, requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::getStatusVideoList(model::VideoStatus videoStatus, int pageIndex)
{
    // 注意：修改用户的头像的 ID 之前，确保用户的头像已经上传服务器
    // 此时的fileId就是服务器返回的， 该图片的 Id

    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["pageIndex"] = pageIndex;
    reqBody["videoStatus"] = videoStatus;
    reqBody["pageCount"] = model::VideoList::PAGE_COUNT;
    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/statusVideoList", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "statusVideoList, 错误原因 " << reason;
            return ;
        }
        // 将个人信息保存在 datacenter中
        auto resultJson = replyObj["result"].toObject();
        dataCenter->setStatusVideoList(resultJson);
        emit dataCenter->getStatusVideoListDone();
        LOG() << "statusVideoList 指定用户视频列表获取成功， requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::checkVideo(const QString &videoid, bool result)
{

    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["videoId"] = videoid;
    reqBody["checkResult"] = result;

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/checkVideo", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "checkVideo, 错误原因 " << reason;
            return ;
        }

        emit dataCenter->checkVideoDone();
        LOG() << "checkVideo , requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::saleVideo(const QString &videoid)
{


    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["videoId"] = videoid;

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/saleVideo", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "saleVideo, 错误原因 " << reason;
            return ;
        }

        emit dataCenter->saleVideoDone();
        LOG() << "saleVideo , requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::discardVideo(const QString &videoid)
{

    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["videoId"] = videoid;

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/haltVideo", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "haltVideo, 错误原因 " << reason;
            return ;
        }
        emit dataCenter->discardVideoDone();
        LOG() << "haltVideo , requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::getAdminInfoByEmail(const QString &email)
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["email"] = email;

    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/getAdminByEmail", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "getAdminByEmail, 错误原因 " << reason;
            return ;
        }

        // 解析出管理员数据，并保存在 datacenter 中
        auto resultJson = replyObj["result"].toObject();
        dataCenter->setAdminList(resultJson, false);
        // 发射信号通知界面更新
        emit dataCenter->getAdminInfoByEmailDone();
        LOG() << "getAdminByEmail , requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::getAdminInfoByStatus(int pageIndex, model::AdminStatus adminStatus)
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["pageIndex"] = pageIndex;
    reqBody["pageCount"] = model::AdminList::PAGE_COUNT;
    reqBody["userStatus"] = adminStatus;


    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/getAdminListByStatus", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "getAdminListByStatus, 错误原因 " << reason;
            return ;
        }

        // 解析出管理员数据，并保存在datacenter 中
        auto resultJson = replyObj["result"].toObject();
        dataCenter->setAdminList(resultJson, true);
        // 发射信号通知界面更新
        emit dataCenter->getAdminInfoByStatusDone();
        LOG() << "getAdminListByStatus , requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::newAdmin(const model::AdminInfo &adminInfo)
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();

    QJsonObject userInfo;
    userInfo["nickname"] = adminInfo.nickname;
    userInfo["roleType"] = adminInfo.roleType;
    userInfo["userStatus"] = adminInfo.userStatus;
    userInfo["email"] = adminInfo.email;

    reqBody["userInfo"] = userInfo;
    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/newAdministrator", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "newAdministrator, 错误原因 " << reason;
            return ;
        }

        // 解析出管理员数据，并保存在datacenter 中
        auto resultJson = replyObj["result"].toObject();
        LOG() << "新增管理员的Id : " << resultJson["userId"].toString();
        dataCenter->setAdminList(resultJson, true);
        // 发射信号通知界面更新
        emit dataCenter->newAdminDone();
        LOG() << "newAdministrator , requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::editAdmin(const model::AdminInfo &adminInfo)
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();

    QJsonObject userInfo;
    userInfo["nickname"] = adminInfo.nickname;
    userInfo["userId"] = adminInfo.userId;
    userInfo["userStatus"] = adminInfo.userStatus;
    userInfo["userMemo"] = adminInfo.userMemo;
    reqBody["userInfo"] = userInfo;
    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/setAdministrator", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "setAdministrator, 错误原因 " << reason;
            return ;
        }

        // 发射信号通知界面更新
        emit dataCenter->editAdminDone();
        LOG() << "setAdministrator , requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::setAdminStatus(const model::AdminInfo &adminInfo)
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["userId"] = adminInfo.userId;
    reqBody["userStatus"] = adminInfo.userStatus;
    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/setStatus", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "setStatus, 错误原因 " << reason;
            return ;
        }

        // 发射信号通知界面更新
        emit dataCenter->setAdminStatusDone();
        LOG() << "setStatus , requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::delAdmin(const QString &userId)
{
    // 1. 构造请求体
    QJsonObject reqBody;

    reqBody["sessionId"] = dataCenter->getLoginSessionId();
    reqBody["userId"] = userId;
    // 2. 发送请求
    auto httpReply = sendHttpRequest("/HttpService/delAdministrator", reqBody);

    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 收到服务器的响应
        bool ok = false;
        QString reason;
        QJsonObject replyObj  = handleHttpResponse(httpReply, ok, reason);
        if (!ok)
        {
            LOG() << "delAdministrator, 错误原因 " << reason;
            return ;
        }

        // 发射信号通知界面更新
        emit dataCenter->delAdminDone();
        LOG() << "delAdministrator , requestId = " << replyObj["requestId"].toString();
    });
}

void NetClient::uploadVideo(const QString &videoPath)
{
    // 1. 构造请求
    // QString queryString;
    // queryString += "requestId=";
    // queryString += makeRquestID();
    // queryString += "&";
    // queryString += "sessionId=";
    // queryString += dataCenter->getLoginSessionId();
    // 构建 URl对象，并设置Url的基础部分
    QUrl url(HTTP_URL + "/HttpService/uploadVideo");
    // 构建请求参数到查询对象中
    QUrlQuery query;
    query.addQueryItem("requestId", makeRquestID());
    query.addQueryItem("sessionId", dataCenter->getLoginSessionId());
    url.setQuery(query);

    // 读取文件数据
    auto videoData = loadFileToByteArray(videoPath);
    // 2. 发送请求
    QNetworkRequest httpReq(url);
    httpReq.setHeader(QNetworkRequest::ContentTypeHeader, "multipart/form-data");
    QNetworkReply* httpReply = httpClient.post(httpReq, videoData);
    LOG() << "收到了uploadVideo请求";
    // 3.检测视频是否被点赞
    connect(httpReply, &QNetworkReply::finished, this, [=](){
        // 解析响应
        bool ok = false;
        QString reason;
        auto bodyObject = handleHttpResponse(httpReply, ok, reason);
        if (ok == false){
            LOG() << "uploadVideo 出错, " << reason;
            httpReply->deleteLater();
            return ;
        }

        // 解析文件ID
        const QString requestId = bodyObject["requestId"].toString();
        auto resultJson = bodyObject["result"].toObject();
        auto fileId = resultJson["fileId"].toString();

        emit dataCenter->uploadVideoDone(fileId);
        httpReply->deleteLater();
        LOG() << "uploadVideo: 上传完成，请求视频文件的ID: " << fileId << " request = " << requestId;
    });
}

QNetworkReply *NetClient::sendHttpRequest(const QString &resourcePath, QJsonObject &reqBody)
{
    reqBody["requestId"] = makeRquestID();
    QNetworkRequest httpReq;
    httpReq.setUrl(HTTP_URL + resourcePath);
    httpReq.setHeader(QNetworkRequest::ContentTypeHeader, "application/json; charset=utf8");

    // 2. 发送和请求
    QJsonDocument document(reqBody);

    QNetworkReply *httpReply = httpClient.post(httpReq, document.toJson());
    return httpReply;
}

QJsonObject NetClient::handleHttpResponse(QNetworkReply *httpReply, bool &ok, QString &reason)
{
    // a. 判定http层面是否出错
    if (httpReply->error() != QNetworkReply::NoError)
    {
        ok = 0;
        reason = httpReply->errorString();

        httpReply->deleteLater();
        return QJsonObject();
    }

    // b. 获取到相应体-需要对响应体进行反序列化
    QByteArray replyBody = httpReply->readAll();
    auto jsonDoc = QJsonDocument::fromJson(replyBody);
    if (jsonDoc.isNull()){
        ok = false;
        reason = "解析Json文件失败, Json文件格式有误";
        httpReply->deleteLater();
        return QJsonObject();
    }
    // c. 判定业务上的逻辑是否正确
    QJsonObject replyObj = jsonDoc.object();
    if (replyObj["errorCode"].toInt() != 0)
    {
        ok = false;
        reason  =  replyObj["errorMsg"].toString();
        httpReply->deleteLater();
        return QJsonObject();
    }
    // d. 解析相应数据
    // 真个json数据对象的解析式子
    /*{
         *  errorCode : 0,
         *  errorMsg : "",
         *  data{
         *     ping : pong
         *  }
         * }
         *
         */
    ok = true;
    httpReply->deleteLater();
    return replyObj;
}
// 请求 id : 以 “R”开头截取 12位UUid得到
const QString NetClient::makeRquestID()
{
    return "R" + QUuid::createUuid().toString().sliced(25, 12);
}
}
