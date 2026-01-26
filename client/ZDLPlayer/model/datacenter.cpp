
#include <qsettings.h>
#include "datacenter.h"
#include <QDir>
#include "../netclient/network.h"
#include <QStandardPaths>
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
    saveDataFile();
}

void model::DataCenter::initDataFile()
{
    // 构造出要保存文件的路径 保存到文件的appdata目录
    QString basePath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QString filePath = basePath + "/ZDLPlayer.json";
    LOG() << filePath;
    //检测路径是否存在
    QDir dir;
    if (!dir.exists(basePath)){
        dir.mkpath(basePath);
    }

    // 在构造好的路径中创建文件
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        LOG() << "打开文件失败" << file.errorString();
        return ;
    }
    // 打开文件成功
    QString data = "{\n\n}";
    file.write(data.toUtf8());
    file.close();
}

void DataCenter::saveDataFile()
{
    QString basePath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QString filePath = basePath + "/ZDLPlayer.json";
    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        LOG() << "打开文件失败" << file.errorString();
        return ;
    }
    // 按照json的方式写入
    // seessionId
    QJsonObject jsonObj;
    jsonObj["loginSessionId"] = loginSessionId;
    // 用户信息类型： 用户类型 和 用户身份
    QJsonArray roleTypeArray;
    for (auto& role : myselfInfo->roleType)
    {
        roleTypeArray.append(role);
    }
    jsonObj["roleType"] = roleTypeArray;

    QJsonArray identityTypeArray;
    for (auto& id : myselfInfo->identityType)
    {
        identityTypeArray.append(id);
    }
    jsonObj["identityType"] = identityTypeArray;
    // 将json写入到文件中
    QJsonDocument jsonDoc(jsonObj);
    QString data = jsonDoc.toJson();
    file.write(data.toUtf8());
    file.close();
}

void DataCenter::loadDataFile()
{
    QString basePath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QString filePath = basePath + "/ZDLPlayer.json";
    LOG() << "load file: " << filePath;
    // 判断文件是否存在不存在就创建
    QFileInfo fileInfo(filePath);
    if (fileInfo.exists() == false)
    {
        initDataFile();
    }

    // 已读的形式打开文件
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        LOG() << "打开文件失败";
        return ;
    }
    // 读取文件内容
    // 解析为 json
    QJsonDocument jsonDoc = QJsonDocument::fromJson(file.readAll());
    if (jsonDoc.isNull()){
        LOG() << "解析json失败！ Json格式有误！";
        return ;
    }

    // 将json解析出来
    auto jsonObj = jsonDoc.object();
    // 先解析 sessionId
    loginSessionId = jsonObj["loginSessionId"].toString();
    //roleType
    if (!myselfInfo){
        myselfInfo = new UserInfo();
    }
    auto roleTypeArray = jsonObj["roleType"].toArray();
    for (int i = 0; i < roleTypeArray.size(); i++)
    {
        myselfInfo->roleType.append(roleTypeArray[i].toInt());
    }

    // identityType
    auto identityTypeArray = jsonObj["identityType"].toArray();
    for (int i = 0; i < identityTypeArray.size(); i++)
    {
        myselfInfo->identityType.append(identityTypeArray[i].toInt());
    }


    // 加载服务器的IP地址和端口号
    QDir dir(QDir::currentPath());
    auto configPath = dir.absolutePath();
    configPath += "/config.ini";
    //读取ini文件中的信息
    LOG() << "configPath : " << configPath;
    QSettings config(configPath, QSettings::IniFormat);;
    config.beginGroup("server");// 进入server节
    serviceUrl += "http://";
    serviceUrl += config.value("serverIp").toString(); // 获取服务器的IP并且
    serviceUrl += ":";
    serviceUrl += config.value("serverPort").toString(); // 读取端口号进行拼接
    LOG() << serviceUrl;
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
    if (0 == videoListArray.size()){
        videoListPtr->setPageIndex(videoListPtr->getPageIndex() - 1);
    }
}

const QString &DataCenter::getServiceUrl()const
{
    return serviceUrl;
}

void model::DataCenter::setAvatar(const QString &fileId)
{
    myselfInfo->avatarFileId = fileId;
}

void model::DataCenter::setUserVideoList(const QJsonObject &videoListJson)
{
    getUserVideoList();
    // 解析视频的信息
    // LOG() << videoListJson;
    QJsonArray videoListArray = videoListJson["videoList"].toArray();
    for (int i = 0; i < videoListArray.size(); i++)
    {
        // 解析出单个视频的信息
        auto videoInfoJson = videoListArray[i].toObject();
        VideoInfo videoInfo;
        videoInfo.loadVideoInfo(videoInfoJson);

        // 将视频的信息添加到用户视频列表中
        userVideoList->videoInfos.emplaceBack(videoInfo);
    }
    int videoTotalCount = videoListArray.size();
    LOG() << "视频的总个数： " << videoTotalCount;
    userVideoList->setVideoTotalCount(videoTotalCount);

    // 如果本次没有获取到新视频，说明后续已经没有新视频了，页面索引不需要+1
    if (0 == videoListArray.size()){
        userVideoList->setPageIndex(videoListPtr->getPageIndex() - 1);
    }

}

VideoList *model::DataCenter::getUserVideoList()
{
    if (nullptr == this->userVideoList){
        userVideoList = new VideoList();
    }

    return userVideoList;
}

void DataCenter::setStatusVideoList(const QJsonObject &videoListJson)
{
    getUserVideoList();
    // 解析视频的信息
    QJsonArray videoListArray = videoListJson["videoList"].toArray();
    for (int i = 0; i < videoListArray.size(); i++)
    {
        // 解析出单个视频的信息
        auto videoInfoJson = videoListArray[i].toObject();
        VideoInfo videoInfo;
        videoInfo.loadVideoInfo(videoInfoJson);

        // 将视频的信息添加到用户视频列表中
        statusVideoList->videoInfos.emplaceBack(videoInfo);
    }
    int videoTotalCount = videoListJson["totalCount"].toInt();
    LOG() << "视频的总个数： " << videoTotalCount;
    statusVideoList->setVideoTotalCount(videoTotalCount);

}

VideoList *DataCenter::getStatusVideoList()
{
    if (nullptr == this->statusVideoList){
        statusVideoList = new VideoList();
    }

    return statusVideoList;
}

void DataCenter::setAdminList(const QJsonObject &resultJson, bool isAdminStatus)
{
    getAdminList();
    if (isAdminStatus){
        // 通过管理员状态获取管理员信息 -- 一次性可以获取多个
        int64_t totalAdminCount = resultJson["totalCount"].toInteger();
        adminList->totalCount = totalAdminCount;

        // 解析一个个管理员信心
        QJsonArray adminArray = resultJson["userList"].toArray();
        for (const auto& x : adminArray){
            auto adminJson = x.toObject();
            AdminInfo adminInfo;
            adminInfo.loadAdminInfo(adminJson);
            adminList->addAdminInfo(adminInfo);
        }
    }else{
        // 通过管理员邮箱获取管理员的信息 -- 一次性只能获取到一个·或者0个
        AdminInfo adminInfo;
        adminInfo.loadAdminInfo(resultJson["userInfo"].toObject());
        adminList->addAdminInfo(adminInfo);
        adminList->totalCount = 1;
    }
}

AdminList *DataCenter::getAdminList()
{
    if (adminList == nullptr){
        adminList = new AdminList();
    }
    return adminList;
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

void model::DataCenter::uploadPhotoAsync(const QByteArray &photoData,  QWidget* whichPage)
{
    httpClient.uploadPhoto(photoData, whichPage);
}

void DataCenter::downLoadVideoAsync(const QString &videoFileId)
{
    httpClient.downloadVideo(videoFileId);
}

void model::DataCenter::uploadVideoAsync(const QString &videpPath)
{
    httpClient.uploadVideo(videpPath);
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
    // 获取到自己的
    httpClient.getUserInfo("");
}

void model::DataCenter::getOtherUserInfoAsync(const QString &userId)
{
    httpClient.getUserInfo(userId);
}

void model::DataCenter::setAvatarAsync(const QString &fileId)
{
    httpClient.setAvatar(fileId);
}

void model::DataCenter::getUserVideoListAsync(const QString &usreId, int pageIndex, VideoStatus videoStatus, const QString& whichPage)
{
    httpClient.getUserVideoList(usreId, pageIndex, videoStatus, whichPage);
}

void DataCenter::deleteVideoAsync(const QString &videoId)
{
    httpClient.deleteVideo(videoId);
}

void model::DataCenter::newAttentionAsync(const QString& userId)
{
    httpClient.newAttention(userId);
}

void DataCenter::delAttentionAsync(const QString& userId)
{
    httpClient.delAttention(userId);
}

void model::DataCenter::getAuthcodeAsync(const QString &email)
{
    httpClient.getAuthcode(email);
}

void model::DataCenter::loginWithEmailAsync(const QString &email, const QString &authCode, const QString &authcodeId)
{
    httpClient.loginWithEmail(email, authCode, authcodeId);
}

void DataCenter::loginWithPasswdAsync(const QString &userName, const QString &passwd)
{
    httpClient.loginWithPasswd(userName, passwd);
}

void model::DataCenter::loginSeesionAsync()
{
    httpClient.loginSeesion();
}

void model::DataCenter::logoutAsync()
{
    httpClient.logout();
}

void DataCenter::setPasswdAsync(const QString &passwd)
{
    httpClient.setPasswd(passwd);
}

void DataCenter::setNicknameAsync(const QString &nickname)
{
    httpClient.setNickname(nickname);
}

void DataCenter::uploadVideoDescAsync(const videoDesc &videoDesc)
{
    httpClient.uploadVideoDesc(videoDesc);
}

void DataCenter::getStatusVideoListAsync(model::VideoStatus videoStatus, int pageIndex)
{
    httpClient.getStatusVideoList(videoStatus, pageIndex);
}

void DataCenter::checkVideoAsync(const QString &videoid, bool result)
{
    httpClient.checkVideo(videoid, result);
}

void model::DataCenter::saleVideoAsync(const QString &videoid)
{
    httpClient.saleVideo(videoid);
}

void model::DataCenter::discardVideoAsync(const QString &videoid)
{
    httpClient.discardVideo(videoid);
}

void DataCenter::getAdminInfoByEmailAsync(const QString &phoneNum)
{
    httpClient.getAdminInfoByEmail(phoneNum);
}

void DataCenter::getAdminInfoByStatusAsync(int pageIndex, AdminStatus adminStatus)
{
    httpClient.getAdminInfoByStatus(pageIndex, adminStatus);
}

void model::DataCenter::newAdminAsync(const AdminInfo &adminInfo)
{
    httpClient.newAdmin(adminInfo);
}

void DataCenter::editAdminAsync(const AdminInfo &adminInfo)
{
    httpClient.editAdmin(adminInfo);
}

void DataCenter::setAdminStatusAsync(const AdminInfo &adminInfo)
{
    httpClient.setAdminStatus(adminInfo);
}

void model::DataCenter::delAdminAsync(const QString &userId)
{
    httpClient.delAdmin(userId);
}

void model::DataCenter::setMyselfInfo(const QJsonObject &myselfJson)
{
    if (!this->myselfInfo){
        this->myselfInfo = new UserInfo();
    }
    myselfInfo->loadUserInfo(myselfJson);
}

UserInfo *model::DataCenter::getMyselfInfo()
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

UserInfo *model::DataCenter::getOtherInfo()
{
    return otherUserInfo;
}

void model::DataCenter::bulidTempUserInfo()
{
    if (myselfInfo == nullptr){
        myselfInfo = new UserInfo();
    }
    // 用户没有个人信息，服务器权限受限，无法从服务器获取用户的个人信息
    myselfInfo->buildTempUserInfo();
}

void model::DataCenter::clearUserInfo()
{
    if (myselfInfo){
        delete myselfInfo;
        myselfInfo = nullptr;
    }
}

DataCenter::DataCenter(QObject *parent)
    : QObject{parent},
    httpClient(this)
{
    // 将文件中的数据读取到 datacenter
    loadDataFile();
    httpClient.setHTTPURL(serviceUrl);
}

}
