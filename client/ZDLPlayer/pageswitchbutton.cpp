#include "pageswitchbutton.h"
#include "util.h"
PageSwitchButton::PageSwitchButton(QWidget *parent)
    : QPushButton{parent}
{
    // 设置按钮大小
    setFixedSize(48, 46);

    btnImage = new QLabel(this);
    btnImage->setGeometry((48 - 24) / 2, 0, 24, 24);

    btnTitle = new QLabel(this);
    btnTitle->setGeometry(0, 30, 48, 16);
    btnTitle->setAlignment(Qt::AlignCenter);

    // 去掉按钮的边框
    setStyleSheet("border:none;");
}

void PageSwitchButton::setImageAndText(const QString &imagePath, const QString &text, int pageId)
{
    btnTitle->setText(text);
    btnImage->setPixmap(QPixmap(imagePath));
    this->pageId = pageId;
}

void PageSwitchButton::setTextColor(const QString &textColor)
{
    btnTitle->setStyleSheet("font-family:微软雅黑;"
                            "font-size:12px;"
                            "font-weight:bold;"
                            "color:" + textColor + ";");
}

void PageSwitchButton::setImage(const QString &imagePath)
{
    btnImage->setPixmap(QPixmap(imagePath));
}

void PageSwitchButton::mousePressEvent(QMouseEvent *event)
{
    // qDebug() << "鼠标在这个页面切换";

    (void) event;
    emit switchPage(pageId);
    LOG() << "按钮" << pageId << "点击了";

}
