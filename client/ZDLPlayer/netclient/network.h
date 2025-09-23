#ifndef NETWORK_H
#define NETWORK_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QJsonDocument>
#include <QByteArray>
#include "../util.h"

namespace model{
class DataCenter;
}

namespace network{
class NetClient : public QObject
{
    Q_OBJECT
public:
    NetClient(model::DataCenter* dataCenter);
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
    // 下载么u
    void downloadVideo(const QString& videoFileId);
private:

    // 用于生成 uuid
    const QString makeRquestID();
    QNetworkReply* sendHttpRequest(const QString& resourcePath, QJsonObject& jsonBody );
    QJsonObject handleHttpResponse(QNetworkReply* httpReply, bool& ok, QString& resaon);

private:
    const QString HTTP_URL = "http://127.0.0.1:8000"; //默认使用本地回环id端口号设置为8000
    QNetworkAccessManager httpClient;
    model::DataCenter* dataCenter;
signals:
};
}
#endif // NETWORK_H
