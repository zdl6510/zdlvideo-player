#include "util.h"
#include "barrageedit.h"

barrageEdit::barrageEdit(QWidget *parent)
    : QLineEdit{parent}
{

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
}

void barrageEdit::onSendBtnClicked()
{
    LOG() << "发送弹幕" << text();
    emit sendBulletScreen(text());
}
