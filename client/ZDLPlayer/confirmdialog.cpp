#include "confirmdialog.h"
#include <QFrame>

ConfirmDialog::ConfirmDialog(QWidget *parent)
    : QDialog{parent}
{
    setWindowFlag(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(1450, 860);

    auto zdlPlayer = ZDLPlayer::getInstance();
    auto point = zdlPlayer->mapToGlobal(QPoint(0, 0));
    move(point);

    // 设置父窗口

    // 遮罩层
    QWidget* bg = new QWidget(this);
    bg->setObjectName("bg");
    bg->setFixedSize(this->maximumSize());
    bg->setStyleSheet("#bg{background-color: rgba(0, 0, 0, 0.3);}");

    // 白色窗口区域
    QFrame* frame = new QFrame(bg);
    frame->setObjectName("container");
    frame->setFixedSize(358, 169);
    frame->move(546, 346);
    frame->setStyleSheet("#container{"
                         "background-color:#ffffff;"
                         "border-radius:10px;}"
                         "*{font-size:16px;"
                         "font-family:微软雅黑;"
                         "}");

    // 窗口文本
    textLabel = new QLabel("确认退出吗？", frame);
    textLabel->setStyleSheet("QLabel{color:#000000;}");
    textLabel->move(115, 40);

    // 确认和去取消按钮
    auto confirmBtn = new QPushButton("确认", frame);
    auto cancelBtn = new QPushButton("取消", frame);

    confirmBtn->setStyleSheet("background-color:#3eceff;"
                              "border-radius:8px;"
                              "color:#ffffff");
    confirmBtn->setFixedSize(100, 38);
    confirmBtn->move(194, 111);
    connect(confirmBtn, &QPushButton::clicked, this, [=](){
        Confirm = true;
        confirmBtn->setStyleSheet("background-color:#3eceff;"
                                  "border-radius:8px;"
                                  "color:#ffffff");
        cancelBtn->setStyleSheet("border-radius:8px;"
                                 "border-1px solid #dedede;");
        close();
    });

    cancelBtn->setStyleSheet("border-radius:8px;"
                             "border:1px solid #dedede;");
    cancelBtn->setFixedSize(100, 38);
    cancelBtn->move(64, 111);
    connect(cancelBtn, &QPushButton::clicked, this, [=](){
        Confirm = false;
        cancelBtn->setStyleSheet("background-color:#3eceff;"
                                  "border-radius:8px;"
                                  "color:#ffffff");
        confirmBtn->setStyleSheet("border-radius:8px;"
                                 "border-1px solid #dedede;");
        close();
    });

}

bool ConfirmDialog::isConfirm() const
{
    return Confirm;
}

void ConfirmDialog::setText(const QString &text)
{
    textLabel->setText(text);
}
