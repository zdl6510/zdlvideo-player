#include "bulletscreenitem.h"
#include <QHBoxLayout>
#include <QPropertyAnimation>
BulletScreenItem::BulletScreenItem(QWidget *parent)
    : QFrame{parent}
{

    setObjectName("bulletScreenWnd");
    setFixedHeight(38);
    // 弹幕文本和用户头像处于水平布局器
    auto layout = new QHBoxLayout(this);
    setLayout(layout);

    // 用户头像
    imageLabel= new QLabel(this);
    imageLabel->setFixedSize(30, 30);
    imageLabel->setScaledContents(true);
    imageLabel->hide();

    // 弹幕的文本
    text = new QLabel(this);
    text->setStyleSheet("font-family:微软雅黑;"
                        "font-size:18px;"
                        "color:#ffffff;"
                        "border:none;");
    text->adjustSize();

    // 将头像和弹幕文本的label添加到layout中
    layout->addWidget(imageLabel);
    layout->addWidget(text);
    layout->setContentsMargins(10, 4, 19, 4);
    layout->setSpacing(8);
}

void BulletScreenItem::setBulletScreenText(const QString &text)
{
    this->text->setText(text);
    this->text->adjustSize();
}

void BulletScreenItem::setBulletScreenIcon(const QPixmap &pixmap)
{
    imageLabel->setPixmap(pixmap);
    imageLabel->show();
    this->setStyleSheet("#bulletScreenWnd{"
                        "border:1px solid #3ecefe;"
                        "border-radius:19px;}");
}

void BulletScreenItem::setBulletScreenAnimation(int x, int duration)
{
    animation = new QPropertyAnimation(this, "pos", this);
    animation->setDuration(duration);
    animation->setStartValue(QPoint(x, 0));
    animation->setEndValue(QPoint(0 - this->width(), 0));

    connect(animation, &QPropertyAnimation::finished, this, [=](){
        delete this;
    });
}

void BulletScreenItem::startAnimation()
{
    show();
    animation->start();
}
