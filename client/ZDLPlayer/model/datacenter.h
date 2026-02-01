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

    // 初始化数据文件
    void initDataFile();
    // 存储数据到文件
    void saveDataFile();
    // 从文件中加载数据到内存
    void loadDataFile();

    // 获取和设置sessionId
    void setSessionId(const QString sessionId);
    const QString & getLoginSessionId()const ;                                                                                                                                                                                             ion() const;                                 ;

    // 获取视频列表的指针对象
    VideoList* getVideoListPtr();
    void setVideoListPtr(QJsonObject& videoListPtr);
    const QString& getServiceUrl() const;

    // 设置用户头像Id
    void setAvatar(const QString& fileId);

    // 获取和设置当前用户的信息
    void setMyselfInfo(const QJsonObject& myselfJson);
    UserInfo* getMyselfInfo() ;
    // 获取和设置其他用户的信息
    void setOtherUserInfo(const QJsonObject& otherJson);
    UserInfo* getOtherInfo();
    // 构建临时用户的个人信息
    void bulidTempUserInfo();

    // 清除个人用户信息
    void clearUserInfo();

    // 获取和设置用户的视频列表
    void setUserVideoList(const QJsonObject& videoListJson);
    VideoList* getUserVideoList();

    // 获取和设置状态视频列表
    void setStatusVideoList(const QJsonObject& videoListJson);
    VideoList* getStatusVideoList();

    // 设置和获取管理员列表
    void setAdminList(const QJsonObject& resultJson, bool isAdminStatus = true);
    AdminList* getAdminList();
public:
    void printBarrages();
private:
    explicit DataCenter(QObject *parent = nullptr);

private:
    static DataCenter* instance;
    KindAndTag* kindAndTag = nullptr;


    // 当前客户端登录的服务器对应的当前的登录会话Id
    QString loginSessionId = "";
    VideoList* videoListPtr = nullptr;
    QString serviceUrl;
    network::NetClient httpClient;

    // 弹幕信息
    // key: 在现在的播放时间， value: 该时间下所有的弹幕信息
    QHash<int64_t, QList<BarrageInfo>> barrages;

    // 保存当前用户的个人信息
    UserInfo* myselfInfo = nullptr;
    // 保存其他用户的信息
    UserInfo* otherUserInfo = nullptr;

    // 保存指定用户的视频列表： 我的视频列表 或 其他用户的视频列表
    VideoList* userVideoList = nullptr;
    // 状态视频列表 --  给视频审核页面使用
    VideoList* statusVideoList = nullptr;

    // 管理员列表
    AdminList* adminList = nullptr;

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
    // 上传图片
    void uploadPhotoAsync(const QByteArray& photoData, QWidget* whichPage);
    // 下载视频
    void downLoadVideoAsync(const QString& videoFileId);
    // 上传视频
    void uploadVideoAsync(const QString& videpPath);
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

    // 设置用户的头像ID
    void setAvatarAsync(const QString& fileId);

    // 获取当前用户的视频列表
    // 当前用户或者是其他用户
    void getUserVideoListAsync(const QString& usreId, int pageIndex, VideoStatus videoStatus, const QString& whichPage);
    // 删除视频
    void deleteVideoAsync(const QString& videoId);
    // 关注
    void newAttentionAsync(const QString& userId);
    // 取消关注
    void delAttentionAsync(const QString& userId);
    // 获取验证码
    void getAuthcodeAsync(const QString& email);
    // 短信登录
    void loginWithEmailAsync(const QString& email, const QString& authCode, const QString& authcodeId);
    // 密码登录
    void loginWithPasswdAsync(const QString& userName, const QString& passwd);
    // session登录
    void loginSeesionAsync();
    // 退出登录
    void logoutAsync();
    // 设置密码
    void setPasswdAsync(const QString& passwd);
    // 设置昵称
    void setNicknameAsync(const QString& nickname);
    // 新增上传视频描述
    void uploadVideoDescAsync(const videoDesc& videoDesc);
    // 获取状态视频列表
    void getStatusVideoListAsync(model::VideoStatus videoStatus, int pageCount);
    // 视频审核
    void checkVideoAsync(const QString& videoid, bool result);
    // 视频上架
    void saleVideoAsync(const QString& videoid);
    // 视频下架
    void discardVideoAsync(const QString& videoid);
    // 获取管理员信息 by phone
    void getAdminInfoByEmailAsync(const QString& phoneNum);
    // 获取管理员信息 by status
    void getAdminInfoByStatusAsync(int pageIndex, AdminStatus adminStatus);
    // 新增管理员
    void newAdminAsync(const AdminInfo& adminInfo);
    // 编辑管理员
    void editAdminAsync(const AdminInfo& adminInfo);
    // 修改管理员状态
    void setAdminStatusAsync(const AdminInfo& adminInfo);
    // 删除管理员
    void delAdminAsync(const QString& userId);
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
    // 上传图片成功
    void uploadPhotoDone(const QString& fileId,  QWidget* whichPage);
    // 下载视频完成
    void downLoadVideoDone(const QString& m3u8path, const QString& videoFileId);
    // 上传视频成功
    void uploadVideoDone(const QString& videpPath);
    // 获取弹幕完成
    void getVideoBarrageDone(const QString& videoId);
    //
    void getIsLikeDone(const QString& videoId, bool isLike);
    // 获取当前用户的信息
    void getMyselfInfoDone();
    // 获取其他用户的信息
    void getOtherUserInfoDone();
    // 设置用户头像
    void setAvatarDone();
    // 获取用户视频列表完成
    void getUserVideoListDone(const QString& usreId, const QString& whichPage);
    // 删除视频成功
    void deleteVideoDone(const QString& videoId);
    // 关注
    void newAttentionDone(const QString& userId);
    // 取消关注
    void delAttentionDone(const QString& userId);
    // 获取验证码成功
    void getAuthcodeDone(const QString& phoneNum);
    // 邮箱登录成功
    void loginWithEmailDone();
    // 邮箱登录失败
    void loginWithEmailFailed(const QString& err);
    // 密码登录成功
    void loginWithPasswdDone();
    // 密码登录失败
    void loginWithPasswdFailed(const QString& err);
    // session登录成功
    void loginSessionDone(bool isTemper);
    // session登录失败
    void loginSessionFailed(const QString& errorInfo);
    // 退出登录成功
    void logoutDone();
    // 设置密码成功
    void setPasswdDone();
    // 设置昵称成功
    void setNicknameDone(const QString& nickname);
    // 新增上传视频描述完成
    void uploadVideoDescDone();
    // 获取状态视频列表成功
    void getStatusVideoListDone();
    // 视频审核
    void checkVideoDone();
    // 视频上架
    void saleVideoDone();
    // 视频下架
    void discardVideoDone();
    // 获取管理员信息 by phone
    void getAdminInfoByEmailDone();
    // 获取管理员信息 by status
    void getAdminInfoByStatusDone();
    // 新增管理员
    void newAdminDone();
    // 编辑管理员
    void editAdminDone(const QString& adminId);
    // 修改管理员状态成功
    void setAdminStatusDone();
    // 删除管理员
    void delAdminDone();
};
}



#endif // DATACENTER_H
