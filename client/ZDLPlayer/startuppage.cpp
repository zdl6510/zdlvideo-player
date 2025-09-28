#include "startuppage.h"
#include <QLabel>
#include "./model/DataCenter.h"
startupPage::startupPage(QDialog *parent)
    : QDialog{parent}
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::Tool);
    setFixedSize(1450, 860);
    setStyleSheet("background-color； #ffffff");
    // 显示图像
    QLabel* imageLabel = new QLabel(this);
    imageLabel->setPixmap(QPixmap(":/images/startupPage/biteshipin.png"));
    imageLabel->move(524, 374);
    initSlots();

}

void startupPage::startTimer()
{
    auto timer = new QTimer();

    // 定时器在时间达到之后会重复触发信号
    timer->setSingleShot(false);
    connect(timer, &QTimer::timeout, this, [=](){
        if (loginSuccess)
        {
            timer->stop();
            delete timer;
            close();
        }
    });
    // 先设置为2s
    // 后面我们需要将这个时间的确定和后台资源的加载关联起来

    timer->start(2000);

    // 完成用户的自动登记，获取用户的个人信息：todo
    // 发送临时用户的登录请求
    auto dataCenter = model::DataCenter::getInstance();
    dataCenter->loginTempUserAsync();

}

void startupPage::initSlots()
{
    // 临时用户登录时成功的信号槽
    auto dataCenter = model::DataCenter::getInstance();
    connect(dataCenter, &model::DataCenter::loginTempUserDone, this, [=](){
        loginSuccess = true;
        dataCenter->bulidTempUserInfo();
    });
}
