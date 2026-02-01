#include <QScreen>
#include <QApplication>
#include <QVBoxLayout>
#include <QLabel>
#include "toast.h"


Toast::Toast(const QString &text, QWidget *widget)
{
    InitUI(text);
    // 定义计时器, 2s后自动关闭
    startTimer(widget);
}

void Toast::InitUI(const QString &text)
{
    // 1. 去除窗口标题，并将窗口设置为透明背景
    // Qt:tool 窗口浮动在主窗口上，窗口图标也不会在任务栏显示
    setWindowFlags(Qt::FramelessWindowHint | Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);
    setFixedSize(800, 60);
    // 2. 窗口添加背景
    auto toastBg = new QWidget(this);
    toastBg->setFixedSize(800, 60);
    toastBg->setStyleSheet("background-color:rgba(102, 102, 102, 0.5);"
                           "border-radius:4px;");

    // 3. 界面设置
    auto layout = new QVBoxLayout(toastBg);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    toastBg->setLayout(layout);

    // 4.创建一个1qlabel 显示文本，添加到layout中
    auto label = new QLabel(toastBg);
    label->setText(text);
    label->setAlignment(Qt::AlignCenter);
    // 设置空间的大小策略， expanding 控件大小的情况会随着父窗口的大小变化而拓展
    label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    label->setStyleSheet("font-family:微软雅黑;"
                         "font-size:14px;"
                         "color:#ffffff;");
    layout->addWidget(label);
    // 5. 设置toast窗口的位置，尽量在屏幕中间靠下的位置
    auto screen = QApplication::primaryScreen();
    auto width = screen->size().width();
    auto height = screen->size().height();
    int x = (width - this->width()) / 2;
    int y = height - this->height() - 100;
    this->move(x, y);
}

void Toast::startTimer(QWidget* widget)
{
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [=](){
        timer->stop();
        this->close();
        this->deleteLater();
        if (widget)
        {
            widget->show();
        }
    });

    timer->start(2000);
}

void Toast::showMessage(const QString &text)
{
    Toast* toast = new Toast(text);
    toast->show();
}

void Toast::showMessage(const QString &text, QWidget *widget)
{
    Toast* toast = new Toast(text, widget);
    toast->show();
}




