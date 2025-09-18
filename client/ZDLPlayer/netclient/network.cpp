#include <QNetworkReply>
#include "network.h"
#include <QNetworkRequest>
#include <QJsonObject>

namespace network{

NetClient::NetClient()
{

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
    reqBody["requstId"] = makeRquestID();
    QNetworkRequest httpReq;
    httpReq.setUrl(HTTP_URL + "/hello");
    httpReq.setHeader(QNetworkRequest::ContentTypeHeader,
                      "application/json;charset=utf8");


    // 2. 发送请求
    QJsonDocument document(reqBody);
    LOG() << document.toJson().toStdString();
    auto httpReply = httpClient.get(httpReq, document.toJson());
    // 3. 异步的发送请求
    // post 方法执行完成之后立马返回，但是此时并不一定立马收到服务器的响应
    // 当客户端收到服务端的响应时，qnetworkreply 会发出finished的信号
    connect(httpReply, &QNetworkReply::finished, this, [&](){
        // 收到服务器的响应
        // a. 判定http层面是否出错
        if (httpReply->error() != QNetworkReply::NoError)
        {
            LOG() << httpReply->errorString();
            httpReply->deleteLater();
            return ;
        }
        // b. 获取到相应体-需要对响应体进行反序列化
        QByteArray replyBody = httpReply->readAll();
        auto jsonDoc = QJsonDocument::fromJson(replyBody);
        if (jsonDoc.isNull()){
            LOG() << "解析Json文件失败, Json文件格式有误";
            httpReply->deleteLater();
            return ;
        }
        // c. 判定业务上的逻辑是否正确
        QJsonObject replyObj = jsonDoc.object();
        if (replyObj["errorCode"].toInt() != 0)
        {
            LOG() << replyObj["errorMsg"].toString();
            httpReply->deleteLater();
            return ;
        }
        // d. 解析相应数据
        // 真个json数据对象的解析式子
        /*{
         *  errorCode : 0,
         *  errorMsg : "",
         *  data{
         *      hello : world
         *  }
         * }
         *
         */
        auto userData = replyObj["data"].toObject();
        LOG() << userData["hello"].toString();

        // e. 通过界面做一些数据的展示处理(根据发送的请求来确定是否需要界面的显示)
    });

}
// 请求 id : 以 “R”开头截取 12位UUid得到
const QString NetClient::makeRquestID()
{
    return "R" + QUuid::createUuid().toString().sliced(25, 12);
}
}
