#include "videobox.h"
#include "ui_videobox.h"
#include <QDir>
#include <util.h>
VideoBox::VideoBox(model::VideoInfo &videoInfo, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::VideoBox)
    ,videoInfo(videoInfo)
{
    ui->setupUi(this);
    ui->delVideoBtn->hide();

    // 安装事件过滤器
    ui->imageBox->installEventFilter(this);
    ui->videoTitle->installEventFilter(this);
    updateVideoInfoUi();

    auto datacenter = model::DataCenter::getInstance();
    // 下载用户封面成功
    connect(datacenter, &model::DataCenter::downLoadPhotoDone, this, &VideoBox::getVideoImageData);
    // 下载用户头像成功
    connect(datacenter, &model::DataCenter::downLoadPhotoDone, this, &VideoBox::getUserAvatarDone);
    // 获取弹幕成功
    // connect(datacenter, &model::DataCenter::getVideoBarrageDone, this, &VideoBox::getVideoBarrageSuccess);
    // 当 moreBtn 被点击之后
    connect(ui->delVideoBtn, &QPushButton::clicked, this, &VideoBox::onMoreBtnClicked);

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

void VideoBox::showMoreBtn(bool isShow)
{
    if (isShow){
        ui->delVideoBtn->show();
    }else{
        ui->delVideoBtn->hide();
    }
}



void VideoBox::onPlayClicked()
{

    // 先从服务器获取数据，在播放之前将所有的弹幕数据全都构建好
    auto datacenter = model::DataCenter::getInstance();
    //断开弹幕创建成功之前的所有槽函数
    disconnect(datacenter, &model::DataCenter::getVideoBarrageDone, nullptr, nullptr);
    connect(datacenter, &model::DataCenter::getVideoBarrageDone, this, &VideoBox::getVideoBarrageSuccess);
    datacenter->getVideoBarrageAsync(videoInfo.videoId);

    // 在弹幕加载成功之后才能播放视频，所以播放视频的部分放在弹幕成功的槽函数中
}

void VideoBox::getVideoImageData(const QString &imageId, QByteArray imageData)
{
    // 确保我们当前的图片是当前 videoBox要设置的视频的封面图
    if (imageId != videoInfo.photoFileId){
        return ;
    }

    // 将图片数据加载到封面中
    // 就需要先将整个数据构造成一个Qpixmap对象

    videoCoverImage.loadFromData(imageData);
    repaint();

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
    setVideoImage(videoInfo.photoFileId);
    //用户头像
    setUserAvatar(videoInfo.userAvatarId);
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

void VideoBox::setVideoImage(const QString &photoFileId)
{
    // 向服务器发起下载图片的请求

    auto datacenter = model::DataCenter::getInstance();
    datacenter->downLoadPhotoAsync(photoFileId);
}

void VideoBox::paintEvent(QPaintEvent *event)
{
    // true 控件在每次绘制时会自动使用调色板中的画刷来自动填充背景
    ui->imageBox->setAutoFillBackground(true);

    // ui->imageBox, 注意 ui->imageBox是qwidget
    // 没有提供直接设置图像的方法， 因此只能使用画笔的方法来设置
    QPalette palette = ui->imageBox->palette();
    // 注意有一天骗的尺寸可能和imageBox的尺寸不幸福，导致图片和空间的关系可能会有问题，因此需要将图片进行缩放
    videoCoverImage = videoCoverImage.scaled(ui->imageBox->size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    QBrush brush(videoCoverImage);
    palette.setBrush(QPalette::Window, brush);
    ui->imageBox->setPalette(palette);
}

void VideoBox::setUserAvatar(const QString &userAvatarId)
{

    // 如果没有设置过头像，使用默认头像
    if (userAvatarId.isEmpty())
    {
        ui->userIcon->setStyleSheet("border-image:url(:/images/myself/defaultAvatar.png);");
    }else{
        auto datacenter = model::DataCenter::getInstance();
        datacenter->downLoadPhotoAsync(userAvatarId);
    }

}
void VideoBox::getUserAvatarDone(const QString& imageId, QByteArray imageData)
{
    // 检测是否为当前用户的头像
    if (imageId != videoInfo.userAvatarId)
    {
        return ;
    }

    // 制作原型头像并设置到界面中
    userAvatar = makeCircleIcon(imageData, ui->userIcon->width() / 2).pixmap(ui->userIcon->size());
    ui->userIcon->setPixmap(userAvatar);

}


void VideoBox::getVideoBarrageSuccess(const QString& videoId)
{
    if (videoInfo.videoId != videoId)
    {
        return ;
    }
    playerPage = new PlayerPage(videoInfo);
    // 通过任务管理器的显示信息可以得知，在每创建一个videoBox时，就会创建一个playerPage，但是显然不合理
    // 所以，我们在开始播放的时候再创建playPage，并绑定槽函数


    // 设置用户头像
    playerPage->setUserAvatar(userAvatar);
    // 显示播放窗口
    playerPage->show();
    // // 现在就要求在服务器下载视频文件进行播放
    // auto datacenter = model::DataCenter::getInstance();
    // datacenter->downLoadVideoAsync(videoInfo.videoFileId);
    // connect(datacenter, &model::DataCenter::downLoadVideoDone, this,
    //         [=](const QString& m3u8path,const QString& videoFileId){
    //     if (videoInfo.videoFileId != videoFileId)
    //         {
    //         return ;
    //     }
    //     playerPage->startPlaying(m3u8path);
    // });

    playerPage->startPlaying();

    connect(playerPage, &PlayerPage::incrementPlayNumber , this, [=](){
        this->videoInfo.playCount++;
        ui->playNum->setText(int2String(this->videoInfo.playCount));
    });
    // 绑定更新视频点赞数的槽函数
    connect(playerPage, &PlayerPage::updateLikeNum, this, [=](int64_t likeCount){
        this->videoInfo.likeCount = likeCount;
        ui->likeNum->setText(int2String(this->videoInfo.likeCount));
    });
}

void VideoBox::onMoreBtnClicked()
{
    // 创建一个菜单，在菜单中添加一个菜单项并设置他的样式
    QString style;
    // 菜单的样式
    style += "QMenu{"
             "background-color:#ffffff;"
             "border:none;"
             "border-radius:6px;"
             "padding:0px;"
             "}";

    // 设置菜单项的样式
    style += "QMenu::item{"
             "background-color:#ffffff;"
             "border:none;"
             "border-radius:6px;"
             "min-width:50px;"
             "min-height:32px;"
             "color:#222222;"
             "padding-left:24px;"
             "}";
    // 菜单项被选中时的样式
    style += "QMenu::item:selected{"
             "background-color:rgb(62, 206, 254);"
             "color : #ffffff;"
             "}";
    // 创建一个菜单
    QMenu menu(this);
    menu.setStyleSheet(style);
    // 如果想要窗口的圆角效果生效，就必须要清除窗口框架上默认的阴影， 并且将菜单设置为透明
    menu.setWindowFlags(menu.windowFlags() | Qt::FramelessWindowHint |
                        Qt::NoDropShadowWindowHint);
    menu.setAttribute(Qt::WA_TranslucentBackground, true);
    // 在菜单中添加一个菜单项，名字为删除
    menu.addAction("删除");
    // 在鼠标点击位置弹出上下文菜单
    // 1. 获取鼠标点击时的位置
    auto point = QCursor::pos();
    QAction* action = menu.exec(point);
    // action: 用户对菜单中指定的action进行点击之后，exec会返回被操作菜单对应的 QAction
    // 否则就返回空
    if (action && action->text() == "删除"){
        // 点击了删除菜单项
        // 删除操作不能直接在videoBox界面处理
        // 因为删除之后还需要处理界面数据的更新
        emit deleteVideo(videoInfo.videoId);
    }
    // 当删除选用你想被点击之后就发射删除信号

}
