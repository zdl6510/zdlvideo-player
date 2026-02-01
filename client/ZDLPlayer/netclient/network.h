#ifndef NETWORK_H
#define NETWORK_H
#include <QUrlQuery>
#include <QObject>
#include <QNetworkAccessManager>
#include <QJsonDocument>
#include <QByteArray>
#include "../util.h"
#include "../model/data.h"
namespace model{
class DataCenter;
}

namespace network{
class NetClient : public QObject
{
    Q_OBJECT
public:
    NetClient(model::DataCenter* dataCenter);

    void setHTTPURL(const QString& HTTP_URL);
    // 给服务器发送hello的请求， 服务器响应 world的结果
    void hello();
    void ping();

    // 临时用户登录
    void loginTempUser();
    // 获取所有的视频列表
    void getAllVideoList();
    // 获取分类标签下的视频列表
    void getAllVideolistInKind(int kind);
    // 获取标签下的视频
    void getAllVideolistInTag(int tag);
    // 获取搜索条件下的视频列表
    void getAllVideolistSearch(const QString& searchText);
    // 获取下载的图片
    void downLoadPhoto(const QString& photoFileId);
    // 上传图片
    void uploadPhoto(const QByteArray& photoData,  QWidget* whichPage);
    // 下载m3u8
    void downloadVideo(const QString& videoFileId);
    // 上传视频
    void uploadVideo(const QString& videoPath);
    // 下载弹幕数据
    void getVideoBarrage(const QString& videoId);
    // 跟新视频的返回值
    void setPlayNum(const  QString& videoId);
    // 检测是否被点赞过
    void getIsLike(const QString& videoId);
    // 更新点赞数据
    void setLikeNum(const QString&videoId);
    //弹幕数据新增
    void loadBarrage(const QString &videoId, const model::BarrageInfo &barrageInfo);

    // 获取用户的信息
    void getUserInfo(const QString& userId);
    // 设置用户的头像Id
    void setAvatar(const QString& fileId);
    // 获取用户的视频列表
    void getUserVideoList(const QString& usreId, int pageIndex, model::VideoStatus videoStatus, const QString& whichPage);
    // 删除用户视频
    void deleteVideo(const QString& videoId);
    // 新关注
    void newAttention(const QString& userId);
    // 取消关注
    void delAttention(const QString& userId);
    // 获取验证码
    void getAuthcode(const QString& email);
    // 用邮箱登录
    void loginWithEmail(const QString &email, const QString &authCode, const QString &authcodeId);
    //使用密码登录
    void loginWithPasswd(const QString& email, const QString& passwd);
    // 使用seesion登录
    void loginSeesion();
    // 退出登录
    void logout();
    // 设置密码
    void setPasswd(const QString& );
    // 设置昵称
    void setNickname(const QString& nickname);
    // 上传视频的描述
    void uploadVideoDesc(const model::videoDesc& videoDesc);
    // 获取状态视频列表
    void getStatusVideoList(model::VideoStatus videoStatus, int pageIndex);
    // 视频审核
    void checkVideo(const QString& videoid, bool result);
    // 视频上架
    void saleVideo(const QString& videoid);
    // 下架视频
    void discardVideo(const QString& videoid);
    // 获取管理员信息
    void getAdminInfoByEmail(const QString& phoneNum);
    // 获取管理员信息 by status
    void getAdminInfoByStatus(int pageIndex, model::AdminStatus adminStatus);
    // 新增管理员
    void newAdmin(const model::AdminInfo &adminInfo);
    // 编辑管理员
    void editAdmin(const model::AdminInfo &adminInfo);
    // 设置管理员状态
    void setAdminStatus(const model::AdminInfo &adminInfo);
    // 删除管理员
    void delAdmin(const QString &userId);
private:

    // 用于生成 uuid
    const QString makeRquestID();
    QNetworkReply* sendHttpRequest(const QString& resourcePath, QJsonObject& jsonBody );
    QJsonObject handleHttpResponse(QNetworkReply* httpReply, bool& ok, QString& resaon);

private:
    QString HTTP_URL = "http://127.0.0.1:8000"; //默认使用本地回环id端口号设置为8000
    QNetworkAccessManager httpClient;
    model::DataCenter* dataCenter;
signals:
};
}
#endif // NETWORK_H
