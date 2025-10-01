#include "startuppage.h"
#include "toast.h"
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
        if (loginSuccess && loginSuccess)
        {
            timer->stop();
            delete timer;
            close();
        }
    });
    // 先设置为2s
    // 后面我们需要将这个时间的确定和后台资源的加载关联起来

    timer->start(2000);
    // 如果sessionId 为空， 说明这个用户是第一次登录，就是临时用户
    // 当前用的seessionId为空，但是当前用户是临时用户，还是使用临时登录的方式
    // 反之就是非临时用户，就可以从文件中加载数据，更新到页面

    auto dataCenter = model::DataCenter::getInstance();
    auto sessionId = dataCenter->getLoginSessionId();
    if (sessionId.isEmpty() || dataCenter->getMyselfInfo()->isTempUser())
    {
        // 临时登录
        dataCenter->loginTempUserAsync();
    }
    else{
        dataCenter->loginSeesionAsync();
    }


}

void startupPage::initSlots()
{
    // 临时用户登录时成功的信号槽
    auto dataCenter = model::DataCenter::getInstance();
    connect(dataCenter, &model::DataCenter::loginTempUserDone, this, [=](){
        loginSuccess = true;
        dataCenter->bulidTempUserInfo();
        mySelfInfoSuccess = true;
    });
    // session登录成功
    connect(dataCenter, &model::DataCenter::loginSessionDone, this, [=](bool isTemper){
        loginSuccess = 1;
        if (isTemper){
            dataCenter->bulidTempUserInfo();
            mySelfInfoSuccess = true;
        }else{
            dataCenter->getMyselfInfoAsync();
        }
    });
    // session登录失败
    connect(dataCenter, &model::DataCenter::loginSessionFailed, this, [=](const QString& err){
        loginSuccess = false;
        Toast::showMessage("session 登录失败，失败原因： " + err);
    });
    connect(dataCenter, &model::DataCenter::getMyselfInfoDone, this, [=](){
        loginSuccess = true;
    });

}
