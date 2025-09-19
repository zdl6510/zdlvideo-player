#ifndef NETWORK_H
#define NETWORK_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QJsonDocument>
#include <QByteArray>
#include "../util.h"

namespace network{
class NetClient : public QObject
{
    Q_OBJECT
public:
    NetClient();
    // 给服务器发送hello的请求， 服务器响应 world的结果
    void hello();
    void ping();

    QNetworkReply* sendHttpRequest(const QString& resourcePath, QJsonObject& jsonBody );
    QJsonObject handleHttpResponse(QNetworkReply* httpReply, bool& ok, QString& resaon);
private:
    const QString HTTP_URL = "http://127.0.0.1:8080"; //默认使用本地回环id端口号设置为8000
    QNetworkAccessManager httpClient;
    // 用于生成 uuid
    const QString makeRquestID();
signals:
};
}
#endif // NETWORK_H
