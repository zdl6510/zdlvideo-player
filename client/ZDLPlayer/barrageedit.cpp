#include "util.h"
#include "barrageedit.h"
#include "toast.h"
#include "./model/datacenter.h"
barrageEdit::barrageEdit(QWidget *parent)
    : QLineEdit{parent}
{
    login = new Login();
    // 设置编辑框的尺寸
    setFixedSize(1030, 32);
    setPlaceholderText("这个视频在说什么");
    setStyleSheet("font-family:微软雅黑；"
                  "font-size：14px;"
                  "color:#dedede;"
                  "background-color:#4d4d4d;"
                  "border:none;"
                  "border-radius:4px;");
    // 左，上，右，下的 margin
    setTextMargins(12, 6, 0, 7);

    // 初始化按钮的特性
    sendBtn = new QPushButton(this);
    sendBtn->setFixedSize(58, 28);
    sendBtn->setText("发送");
    sendBtn->setCursor(QCursor(Qt::ArrowCursor));
    sendBtn->setStyleSheet("background-color:#3ecefe;"
                           "color:#ffffff;"
                           "border-radius:4px;"
                           "font-family:微软雅黑;"
                           "font-size:14px;");

    sendBtn->move(width() - sendBtn->width() - 2, 2);
    connect(sendBtn, &QPushButton::clicked, this, &barrageEdit::onSendBtnClicked);

    connect(login, &Login::loginSuccess, this, [=](){
        setPlaceholderText("发个友善的弹幕~~~");
        sendBtn->setText("发送");
    });

}

void barrageEdit::mousePressEvent(QMouseEvent *event)
{
    // 当用户点击弹幕编辑框时，我们需要显示用户是否登录
    // 如果是临时用户就需要显示让用户登录
    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    if (myselfInfo->isTempUser()){
        if (this->placeholderText() != "请先登录或注册!"){
        this->setPlaceholderText("请先登录或注册!");
        sendBtn->setText("登录");
        }else{

            Toast::showMessage("请先登录或注册!", login);
        }
    }

}

void barrageEdit::onSendBtnClicked()
{
    if (sendBtn->text() == "登录")
    {
        Toast::showMessage("请先登录或注册!", login);
    }else{
        if (text().isEmpty())
        {
            Toast::showMessage("请先输入弹幕内容！");
            return ;
        }
        emit sendBulletScreen(text());
    }

}
