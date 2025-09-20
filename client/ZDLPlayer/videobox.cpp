#include "videobox.h"
#include "ui_videobox.h"
#include <QDir>
#include <util.h>
VideoBox::VideoBox(const model::VideoInfo &videoInfo, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::VideoBox)
    ,videoInfo(videoInfo)
{
    ui->setupUi(this);
    ui->delVideoBtn->hide();
    playerPage = new PlayerPage();
    // 安装事件过滤器
    ui->imageBox->installEventFilter(this);
    ui->videoTitle->installEventFilter(this);
    updateVideoInfoUi();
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

void VideoBox::updateVideoInfoUi()
{
    // 设置视频标题
    ui->videoTitle->setText(videoInfo.videoTitle);
    // 点赞数
    // 数字小于 1000 直接显示 数字，否则显示小数标识
    ui->likeNum->setText(int2DoubleString(videoInfo.likeCount));
    // 用户昵称
    ui->userNickName->setText(videoInfo.nickName);
    // 上传时间
    ui->uploadTime->setText(videoInfo.videoUpTime);
    // 视频时间
    // 时间需要单独处理
    setVideoDuration(videoInfo.videoDuration);
    // 播放数
    ui->playNum->setText(int2DoubleString(videoInfo.playCount));
    // 视频封面

    //用户头像

}

void VideoBox::setVideoDuration(int64_t duration)
{
    QString time;
    // 小时如果存在就显示
    if (duration / 60 / 60)
    {
        time += QString::asprintf("%02lld", duration / 60 /60);

    }
    // 拼接分秒
    time += QString::asprintf("%02lld:%02lld", duration / 60, duration % 60);
    ui->videoDuration->setText(time);
}
