#include "videobox.h"
#include "ui_videobox.h"
#include <QDir>
#include <util.h>
VideoBox::VideoBox(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::VideoBox)
{
    ui->setupUi(this);
    ui->delVideoBtn->hide();
    playerPage = new PlayerPage();
    // 安装事件过滤器
    ui->imageBox->installEventFilter(this);
    ui->videoTitle->installEventFilter(this);

}

VideoBox::~VideoBox()
{
    delete ui;
}

bool VideoBox::eventFilter(QObject *watched, QEvent *event)
{
    if (ui->imageBox == watched || ui->videoTitle == watched)
    {
        if (event->type() == QEvent::MouseButtonPress)
        {
            // // 显示播放窗口
            // LOG() << "打开播放窗口";
            onPlayClicked();
            return true;
        }
    }

    return QObject::eventFilter(watched, event);
}



void VideoBox::onPlayClicked()
{
    // 显示播放窗口
    playerPage->show();

    //获取视频的路径，将视频路径交给playerPage, 让playerPage完成视频的播放
    QDir dir = QDir::current();
    dir.cdUp();
    dir.cdUp();
    // 后面动态的获取视路径
    QString videoPath = "C:\\Users\\jtsws\\Downloads\\test.mp4";
    playerPage->startPlaying(videoPath);
}
