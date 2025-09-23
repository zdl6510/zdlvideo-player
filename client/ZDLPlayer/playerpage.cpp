#include "playerpage.h"
#include "util.h"
#include "ui_playerpage.h"
#include "toast.h"
#include <QPoint>
#include <QMouseEvent>
#include <QShortcut>
#include "login.h"
#include "toast.h"
#include "./model/DataCenter.h"


PlayerPage::PlayerPage(model::VideoInfo& videoInfo, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PlayerPage)
    ,videoInfo(videoInfo)
{
    ui->setupUi(this);
    setWindowFlag(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_ShowModal);

    volumeBox = new Volume(this);
    mpvplayer = new MpvPlayer(ui->screen);

    /*************设置快捷键, 空格快捷键--> 播放和暂停切换**************************/
    auto shortCut = new QShortcut(ui->playBtn);
    QKeySequence keySequence(" ");
    shortCut->setKey(keySequence);
    connect(shortCut, &QShortcut::activated, this, [&](){
        ui->playBtn->animateClick();
    });
    /******************/

    /*********初始化弹幕**********/
    initBarrageArea();

    connect(ui->minBtn, &QPushButton::clicked, this, &QWidget::showMinimized);
    connect(ui->quitBtn, &QPushButton::clicked, this, &QWidget::close);
    connect(ui->volumeBtn, &QPushButton::clicked, this, &PlayerPage::onVolumeBtnClicked);
    // 倍速窗口
    speedBox = new playSpeed(this);
    connect(ui->speedBtn, &QPushButton::clicked, this, &PlayerPage::onPlaySpeedClicked);

    connect(ui->likeImageBtn, &QPushButton::clicked, this, &PlayerPage::onlikeImageBtnClicked);
    connect(ui->playBtn, &QPushButton::clicked, this, &PlayerPage::onplayBtnCicked);
    // 初始化 mpv

    // 倍速信号的触发
    connect(speedBox, &playSpeed::setPlayspeed, this, &PlayerPage::onPlaySpeedChanged);

    // 静音信号触发
    connect(volumeBox, &Volume::setMute, this, &PlayerPage::onMuteChanged);

    // 音量改变信号触发
    connect(volumeBox, &Volume::setVolume, this, &PlayerPage::onVolumeChanged);

    // 播放视频进度改变
    connect(mpvplayer, &MpvPlayer::playPositionChanged, this, &PlayerPage::onPlayerPositionChanged);

    // 实现seek功能（通过进度条的拖拽实现视频的播放进度变化）
    connect(ui->videoSlider, &playSlider::setPlayProgress, this, &PlayerPage::onSetPlayProgress);

    // 实现弹幕的实时关闭操作
    connect(ui->bulletScreenBtn, &QPushButton::clicked, this, &PlayerPage::onBulletScreenBtnClicked);

    // 实现弹幕发送信号车里的槽函数
    connect(ui->bulletScreenText, &barrageEdit::sendBulletScreen, this, &PlayerPage::onSendBulletScreenBtnClicked);
}

PlayerPage::~PlayerPage()
{
    delete ui;
    delete mpvplayer;
}

void PlayerPage::mousePressEvent(QMouseEvent *event)
{
    // 先获取鼠标按下时，相对于窗口的文职
    QPoint point = event->position().toPoint();
    if (ui->playHead->geometry().contains(point))
    {
        if (event->button() == Qt::LeftButton)
        {
            //计算鼠标按下后的全局坐标和窗口左上角的相对偏移
            // 在整个移动过程中，该偏移不能发生改动
            DragPoint = event->globalPosition().toPoint() - geometry().topLeft();

            return ;
        }
    }
    QWidget::mousePressEvent(event);
}

void PlayerPage::mouseMoveEvent(QMouseEvent *event)
{
    auto point = event->position().toPoint();
    if (event->buttons() == Qt::LeftButton && ui->playHead->geometry().contains(point))
    {
        move(event->globalPosition().toPoint() - DragPoint);

        // 还需要将弹幕窗口移动到播放窗口的下方
        QPoint point = geometry().topLeft(); // 播放窗口的左上角
        point.setY(point.ry() + ui->playHead->height());
        barrageArea->move(point);
    }

    QWidget::mouseMoveEvent(event);
}

void PlayerPage::startPlaying()
{
    // 再开始播放时，构造好弹幕数据
    buildBulletScreenData();


    // attention 视频在加载成功的时候，在还没有播放的时候，mpv已经触发了一个
    //时间属性发生变化的信号，在信号槽函数中，给playtime进行了 ++, 这会导致 playtime多加了一次
    // 因此需要将初始化视频成功的时候将 playertime 设置为-1
    playTime = -1;
    QString m3u8FileId =  model::DataCenter::getInstance()->getServiceUrl() +
                         "/HttpService/downloadVideo?fileId=";
    m3u8FileId += videoInfo.videoFileId;
    mpvplayer->startPlay(m3u8FileId);
    // 初始时先设置为暂停状态，当视频加载成功后再开始播放
    mpvplayer->pause();
}

void PlayerPage::onVolumeBtnClicked()
{
    // 获取播放窗口的左上角的坐标，将其转换为基于屏幕的坐标
    auto globalPoint = mapToGlobal(QPoint(0, 0));
    // LOG() << globalPoint;
    moveWindows(globalPoint);
    volumeBox->show();
}

void PlayerPage::onPlaySpeedClicked()
{
    auto globalPoint = mapToGlobal(QPoint(0, 0));
    moveWindows(globalPoint);
    speedBox->show();
}

void PlayerPage::onlikeImageBtnClicked()
{
    // auto loginPage = new Login();
    // loginPage->exec();
    // Toast::showMessage("用户对视频点赞");

    auto login = new Login();
    Toast::showMessage("先登录，登录完成之后才能点赞", login);
}

void PlayerPage::onplayBtnCicked()
{
    if (isPlay)
    {
        mpvplayer->pause();
        ui->playBtn->setStyleSheet(
            "border-image : url(:/images/PlayPage/zanting.png);");
    }
    else
    {
        mpvplayer->play();
        ui->playBtn->setStyleSheet(
            "border-image : url(:/images/PlayPage/bofang.png);");
    }
    isPlay = !isPlay;

    // 重新点击播放按钮
    if (playTime == videoInfo.videoDuration && isPlay)
    {
        startPlaying();
        mpvplayer->play();
    }
}

void PlayerPage::onPlaySpeedChanged(double speed)
{
    mpvplayer->setPlaySpeed(speed);
}

void PlayerPage::onMuteChanged(bool change)
{
    mpvplayer->setMute(change);
}

void PlayerPage::onVolumeChanged(int volume)
{
    mpvplayer->setVolume(volume);
}

void PlayerPage::onPlayerPositionChanged(int64_t seconds)
{
    // LOG() << seconds;

    // UI set current timer pos
    this->playTime ++;
    auto currentTime = secondsToTime(this->playTime);
    auto totalTimeString = secondsToTime(videoInfo.videoDuration);
    ui->videoDuration->setText(currentTime + "/" + totalTimeString);

    ui->videoSlider->setPlayStep((double)this->playTime / videoInfo.videoDuration);

    if (videoInfo.videoDuration == this->playTime)
    {
        isPlay = false;
        ui->playBtn->setStyleSheet("border-image:url(:/images/PlayPage/zanting.png)");
        mpvplayer->play();
    }

    // 更新弹幕数据
    showBulletScreen();
}

void PlayerPage::onSetPlayProgress(double playRatio)
{
    // 根据进度条的比率计算当前的播放时间
    playTime = playRatio * videoInfo.videoDuration;
    mpvplayer->setCurrentPlayPosition(playTime);

    // 点击进度条之后， playtime 已经计算好了，不需要对playtime碱性加一操作
    //但是设置播放位置： setcurrentPlayPosition 内部会对playtime进行加1操作
    //因此需要给 playtime 进行减1操作
    playTime -= 1;
}

void PlayerPage::onBulletScreenBtnClicked()
{
    isBullet = !isBullet;
    if (isBullet)
    {
        // 打开弹幕
        barrageArea->show();
        // 图标变化
        ui->bulletScreenBtn->setStyleSheet("border-image:url(:/images/PlayPage/danmu.png);");
    }else{
        // 弹幕关闭
        barrageArea->hide();
        // 图标变化
        ui->bulletScreenBtn->setStyleSheet("border-image:url(:/images/PlayPage/danmuguan.png);");
    }
}

void PlayerPage::onSendBulletScreenBtnClicked(const QString &text)
{
    // 在这之前还需要有一个重要的条件，就是用户必须要登录才能够发送数据

    if (!isBullet){
        // 如果弹幕窗口关闭
        Toast::showMessage("请打开弹幕开关....");
        return ;
    }
    BulletScreenItem* bsItem = new BulletScreenItem(top);
    bsItem->setBulletScreenText(text);
    bsItem->setBulletScreenIcon(QPixmap(":/images/homePage/touxiang.png"));
    int64_t duration = 10000 * top->width() / static_cast<double>(top->width() + 30 * 18);
    bsItem->setBulletScreenAnimation(top->width(), duration);
    bsItem->startAnimation();
}

void PlayerPage::moveWindows(const QPoint &point)
{
    // 现在这个 point就是基于屏幕的全局坐标
    QPoint newPoint = point + QPoint(this->width() - volumeBox->width() - 13, 500);
    volumeBox->move(newPoint);

    newPoint = point + QPoint(this->width() - speedBox->width() - 82, 536);
    speedBox->move(newPoint);
}

void PlayerPage::initBarrageArea()
{
    // 创建弹幕的显示区域对话框， 该对话框没有边框，背景透明
    barrageArea = new QDialog(this);
    barrageArea->setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    barrageArea->setAttribute(Qt::WA_TranslucentBackground);
    barrageArea->setMinimumSize(this->width(), 38 * 3);

    // 垂直布局器，添加到对话框
    auto layout = new QVBoxLayout(barrageArea);

    // 在弹幕区域显示三行弹幕
    // top, middle, bottom
    top = new QFrame(this);
    top->setFixedSize(this->width(), 38);
    // top->setStyleSheet("background-color:green;");

    middle = new QFrame(this);
    middle->setFixedSize(this->width(), 38);
    // middle->setStyleSheet("background-color:red;");

    bottom = new QFrame(this);
    bottom->setFixedSize(this->width(), 38);
    // bottom->setStyleSheet("background-color:blue;");

    layout->addWidget(top);
    layout->addWidget(middle);
    layout->addWidget(bottom);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);


    // 移动到弹幕播放窗口的head底下
    QPoint point = mapToGlobal(QPoint(0, 0));
    point.setY(point.y() + ui->playHead->height());
    barrageArea->move(point);
    barrageArea->show();
}

void PlayerPage::buildBulletScreenData()
{
    QList<BulletScreenInfo> bulletScreenList;
    // 构造不同时间点的弹幕
    for (int i = 1; i <= 3; i++)
    {
        BulletScreenInfo bsItem("1000014", i, "我是弹幕" + QString::number(i));
        bulletScreenList.append(bsItem);
        bulletscreens.insert(bsItem._playTime, bulletScreenList);
        bulletScreenList.clear();
    }

    // 构造相同时间点下的多条弹幕
    for (int i = 4; i < 10; i++)
    {
        BulletScreenInfo bsItem("1000001", 5, "我是弹幕" + QString::number(i));
        bulletScreenList.append(bsItem);
    }
    bulletscreens.insert(5, bulletScreenList);
    bulletScreenList.clear();
}

void PlayerPage::showBulletScreen()
{
    BulletScreenItem* bsItem = nullptr;
    // 1.获取当前playTime 点的所有弹幕
    QList<BulletScreenInfo> bulletscreen = bulletscreens.value(playTime);
    // for (auto& x : bulletscreen)
    // {
    //     LOG() << x._playTime << ":" << x._text;
    // }

    // 2. 将弹幕显示出来
    int xTop, xMiddle, xBottom;
    xTop = xMiddle = xBottom = top->width();
    for (int i = 0; i < bulletscreen.size(); i++)
    {
        BulletScreenInfo& bsInfo = bulletscreen[i];
        if (0 == i % 3)
        {
            // 显示在第一行
            bsItem = new BulletScreenItem(top);
            bsItem->setBulletScreenText(bsInfo._text);
            int duartion = 10000 * xTop / static_cast<double>(top->width() + 30 * 18);
            // 还需要给弹幕设置动画属性, 需要
            bsItem->setBulletScreenAnimation(xTop, duartion);
            // LOG() << bsInfo._playTime << ":" << bsInfo._text << ":" << bsItem->imageLabel->x();
            // 同一行间隔4个汉字，因为每个汉字的大小为18px
            xTop += 4 * 18 + bsItem->width();
        }
        else if (1 == i % 3)
        {
            // 显示在第二行
            int duartion = 10000 * xMiddle / static_cast<double>(top->width() + 30 * 18);
            bsItem = new BulletScreenItem(middle);
            bsItem->setBulletScreenText(bsInfo._text);

            // 还需要给弹幕设置动画属性, 需要
            bsItem->setBulletScreenAnimation(xMiddle, duartion);
            // LOG() << bsInfo._playTime << ":" << bsInfo._text << ":" << bsItem->imageLabel->x() << ":" << bsItem->imageLabel->y();
            // 同一行间隔4个汉字，因为每个汉字的大小为18px
            xMiddle += 4 * 18 + bsItem->width();
        }
        else
        {
            int duartion = 10000 * xBottom / static_cast<double>(bottom->width() + 30 * 18);
            // 显示在第三行
            bsItem = new BulletScreenItem(bottom);
            bsItem->setBulletScreenText(bsInfo._text);

            // 还需要给弹幕设置动画属性, 需要
            bsItem->setBulletScreenAnimation(xBottom + 2 * 18, duartion);
             // LOG() << bsInfo._playTime << ":" << bsInfo._text << ":" << bsItem->imageLabel->x();
            // 同一行间隔4个汉字，因为每个汉字的大小为18px
            xBottom += 4 * 18 + bsItem->width();
        }
        bsItem->startAnimation();
    }
}


