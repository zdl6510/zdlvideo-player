#ifndef DATACENTER_H
#define DATACENTER_H

#include<QMap>
#include <QObject>
#include "data.h"
#include <QJsonArray>
#include "../netclient/network.h"
//由于在netclient中我们已经包含了datacenter 这样就会引起递归式包含头文件的错误
// 解决发放就是，使用前置声明！！
namespace model{
class DataCenter : public QObject
{
    Q_OBJECT
public:
    static DataCenter* getInstance();
    const KindAndTag* getKindAndTagClassPtr();
    // 析构函数
    ~DataCenter();

    // 获取和设置sessionId
    void setSessionId(const QString sessionId);
    const QString & getLoginSessionId()const ;                                                                                                                                                                                             ion() const;                                 ;

    // 获取视频列表的指针对象
    VideoList* getVideoListPtr();
    void setVideoListPtr(QJsonObject& videoListPtr);
    const QString& getServiceUrl() const;
public:
    // 对应的请求方法
    void helloAsync();
    void pingAsync();

    // 临时用户登录
    void loginTempUserAsync();
    // 获取所有的视频列表
    void getAllVideoListAsync();
    // 获取视频分类标签下的列表
    void getAllVideolistInKindAsync(int kind);
    // 获取标签视频列表信息
    void getAllVideolistInTagAsync(int tag);
    // 获取搜索视频列表信息
    void getAllVideolistSearchAsync(const QString& searchText);
    // 下载图片
    void downLoadPhotoAsync(const QString& photoFileId);
    // 下载视频
    void downLoadVideoAsync(const QString& videoFileId);
    // 设置和获取弹幕数据
    QHash<int64_t, QList<BarrageInfo>>& getBarrageData() ;
    void setBarrageData(const QJsonArray& barrageArray);

    // 获取弹幕数据
    void getVideoBarrageAsync(const QString& videoId);

    // 更新视频的播放数
    void setPlayNumberAsync(const QString&);

    // 检测视频是否被点赞过
    void getIsLikeAsync(const QString& videoId);

    // 更新点赞数据
    void setLikeNumAsync(const QString& videoId);

    // 新增弹幕
    void loadBarrageAsync(const QString& videoId, const BarrageInfo& barrageInfo);

    // 获取当前用户的信息
    void getMyselfInfoAsync();
    // 获取其他用户的信息
    void getOtherUserInfoAsync(const QString& userId);
public:

    // 获取和设置当前用户的信息
    void setMyselfInfo(const QJsonObject& myselfJson);
    const UserInfo* getMyselfInfo() const;
    // 获取和设置其他用户的信息
    void setOtherUserInfo(const QJsonObject& otherJson);
    const UserInfo* getOtherInfo() const ;
    void printBarrages();
private:
    explicit DataCenter(QObject *parent = nullptr);

private:
    static DataCenter* instance;
    KindAndTag* kindAndTag = nullptr;


    // 当前客户端登录的服务器对应的当前的登录会话Id
    QString loginSessionId = "";
    VideoList* videoListPtr = nullptr;
    const QString serviceUrl = "http://127.0.0.1:8000";
    network::NetClient httpClient;

    // 弹幕信息
    // key: 在现在的播放时间， value: 该时间下所有的弹幕信息
    QHash<int64_t, QList<BarrageInfo>> barrages;

    // 保存当前用户的个人信息
    UserInfo* myselfInfo = nullptr;
    // 保存其他用户的信息
    UserInfo* otherUserInfo = nullptr;
signals:
    void helloDone();
    void pingDone();

    // 临时用户登录成功
    void loginTempUserDone();
    // 获取视频列表信息成功
    void getAllVideoListDone();
    // 获取分类视频列表信息成功
    void getAllVideolistInKindDone();
    // 获取标签视频列表信息成功
    void getAllVideolistInTagDone();
    // 获取搜索视频列表信息成功
    void getAllVideolistSearchDone();
    // 下载图片完成
    void downLoadPhotoDone(const QString& photoFile, QByteArray imageData);
    // 下载视频完成
    void downLoadVideoDone(const QString& m3u8path, const QString& videoFileId);
    // 获取弹幕完成
    void getVideoBarrageDone(const QString& videoId);
    //
    void getIsLikeDone(const QString& videoId, bool isLike);
    // 获取当前用户的信息
    void getMyselfInfoDone();
    // 获取其他用户的信息
    void getOtherUserInfoDone();
};
}



#endif // DATACENTER_H
