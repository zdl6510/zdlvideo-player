#include "startuppage.h"
#include <QLabel>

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
}

void startupPage::startTimer()
{
    auto timer = new QTimer();
    connect(timer, &QTimer::timeout, this, [=](){
        timer->stop();
        delete timer;
        close();
    });
    // 先设置为2s
    // 后面我们需要将这个时间的确定和后台资源的加载关联起来

    timer->start(2000);

    // 完成用户的自动登记，获取用户的个人信息：todo
}
