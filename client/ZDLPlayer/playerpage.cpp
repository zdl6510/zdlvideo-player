#include "playerpage.h"
#include "util.h"
#include "ui_playerpage.h"
#include "toast.h"
#include <QPoint>
#include <QMouseEvent>
#include <QShortcut>
#include "toast.h"
#include "./model/DataCenter.h"
#include "zdlplayer.h"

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
    login = new Login();
    updateVideoInfoUI();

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
    connect(mpvplayer, &MpvPlayer::endOfPlayList, this, &PlayerPage::onEndOfPlayList);
    // 绑定quit按钮的槽函数
    connect(ui->quitBtn, &QPushButton::clicked, this, &PlayerPage::onQuitBtnClicked);
    //
    likeCount = videoInfo.likeCount;
    auto datacenter = model::DataCenter::getInstance();
    connect(datacenter, &model::DataCenter::getIsLikeDone, this, [&](const QString& videoId, bool isLike){
        if (videoId != this->videoInfo.videoId)
        {
            return ;
        }
        if (isLike)
        {
            ui->likeImageBtn->setStyleSheet("border-image:url(:/images/PlayPage/dianzan.png);");
        }else{
            ui->likeImageBtn->setStyleSheet("border-image:url(:/images/PlayPage/quxiaodianzan.png);");
        }
        this->isLike = isLike;
    });
    datacenter->getIsLikeAsync(videoInfo.videoId);
    // 当头像按钮被点击
    connect(ui->userAvatar, &QPushButton::clicked, this, &PlayerPage::onUserAvatarBtnClicked);
}

PlayerPage::~PlayerPage()
{
    delete ui;
    delete mpvplayer;
    delete login;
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
    QString m3u8FileId =  model::DataCenter::getInstance()->getServiceUrl() +
                         "/HttpService/downloadVideo?fileId=";
    m3u8FileId += videoInfo.videoFileId;

    isUpdatePlayNum = false;
    mpvplayer->startPlay(m3u8FileId);

    ui->videoSlider->setPlayStep(0);
    // 初始时先设置为暂停状态，当视频加载成功后再开始播放
    mpvplayer->pause();
    mpvplayer->setVolume(volumeBox->getVolume());
}

void PlayerPage::setUserAvatar(QPixmap& userAvatar)
{
    ui->userAvatar->setIcon(QIcon(userAvatar));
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
    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    if (myselfInfo->isTempUser())
    {
        Toast::showMessage("先登录，登录完成之后才能点赞", login);
        return ;
    }
    // 如果视频的状态是待审核状态就不需要点赞设置
    if (videoInfo.videoStatus == model::VideoStatus::waitForChecking){
        Toast::showMessage("视频审核中，点赞功能禁止！");
        return ;
    }

    isLike = !isLike;
    if (isLike)
    {
        likeCount++;
        ui->likeImageBtn->setStyleSheet("border-image:url(:/images/PlayPage/dianzan.png);");
    }else{
        likeCount--;
        ui->likeImageBtn->setStyleSheet("border-image:url(:/images/PlayPage/quxiaodianzan.png);");
    }
    // 更新点赞数量
    ui->likeNum->setText(int2String(likeCount));
}

void PlayerPage::onplayBtnCicked()
{
    isPlay = !isPlay;
    if (isPlay)
    {
        mpvplayer->play();
        ui->playBtn->setStyleSheet(
            "border-image : url(:/images/PlayPage/bofang.png);");
    }
    else
    {
        mpvplayer->pause();
        ui->playBtn->setStyleSheet(
            "border-image : url(:/images/PlayPage/zanting.png);");
    }
    if (!isUpdatePlayNum)
    {
        updatePlayNum();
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

void PlayerPage::onPlayerPositionChanged(int64_t playTime)
{

    auto currentTime = secondsToTime(playTime);
    auto totalTimeString = secondsToTime(videoInfo.videoDuration);
    ui->videoDuration->setText(currentTime + "/" + totalTimeString);

    ui->videoSlider->setPlayStep((double)playTime / videoInfo.videoDuration);

    // 更新弹幕数据
    showBulletScreen();
}

void PlayerPage::onSetPlayProgress(double playRatio)
{
    // 根据进度条的比率计算当前的播放时间
    int64_t playTime = playRatio * videoInfo.videoDuration;
    mpvplayer->setCurrentPlayPosition(playTime);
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
    // 如果视频的状态是待审核状态就不需要点赞设置
    if (videoInfo.videoStatus == model::VideoStatus::waitForChecking){
        Toast::showMessage("视频审核中弹幕功能禁止！");
        return ;
    }

    // 在这之前还需要有一个重要的条件，就是用户必须要登录才能够发送数据
    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    if (myselfInfo->isTempUser())
    {
        Toast::showMessage("先登录，登录完成之后才能发送弹幕", login);
        return ;
    }

    if (!isBullet){
        // 如果弹幕窗口关闭
        Toast::showMessage("请打开弹幕开关....");
        return ;
    }
    if (text.isEmpty()){
        Toast::showMessage("请先输入弹幕信息");
        return ;
    }
    // 构造我们在界面显示额度弹幕元素
    BulletScreenItem* bsItem = new BulletScreenItem(top);
    bsItem->setBulletScreenText(text);
    // 发送弹幕时需要使用当前用户的头像
    bsItem->setBulletScreenIcon(makeCircleIcon(logUserAvatar, 13).pixmap(26, 26));
    int64_t duration = 10000 * top->width() / static_cast<double>(top->width() + 30 * 18);
    bsItem->setBulletScreenAnimation(top->width(), duration);
    bsItem->startAnimation();
    // 将弹幕信息发送到群服务器
    model::BarrageInfo barrageInfo;
    barrageInfo.playTime = mpvplayer->getCurPlayTime();
    barrageInfo.text = text;
    barrageInfo.userId = myselfInfo->userId;
    //barrageInfo.barrageId
    datacenter->loadBarrageAsync(videoInfo.videoId, barrageInfo);

    //将发送的弹幕数据本地缓存一份
    auto& barrageDatas = datacenter->getBarrageData();
    barrageDatas[barrageInfo.playTime].emplace_back(barrageInfo);
    // 清空弹幕数据编辑框
    ui->bulletScreenText->setText("");
}

void PlayerPage::onEndOfPlayList()
{
    // 当整个视频播放完成之后，将播放按钮的图标 以及播放状态设置为暂停
    isPlay = false;
    ui->playBtn->setStyleSheet("border-image:url(:/images/PlayPage/zanting.png);");

    // 重新加载视频
    startPlaying();
}

void PlayerPage::onQuitBtnClicked()
{
    if (likeCount != videoInfo.likeCount)
    {
        // 视频的嗲咱信息发生了改变，给服务器同步
        auto datacenter = model::DataCenter::getInstance();
        datacenter->setLikeNumAsync(videoInfo.videoId);

        // 更新视频系列表中的点赞信息 首页和我的页面
        videoInfo.likeCount = likeCount;
        auto videoListPtr = datacenter->getVideoListPtr();
        videoListPtr->updateLikeNumber(videoInfo.videoId, videoInfo.likeCount);

        // 更新我的页面上的视频列表
        auto uservideoListPtr = datacenter->getVideoListPtr();
        if (!uservideoListPtr->videoInfos.isEmpty())
            videoListPtr->updateLikeNumber(videoInfo.videoId, videoInfo.likeCount);
        // 更新状态页面的视频状态列表
        auto statusvideoListPtr = datacenter->getVideoListPtr();
        if (!statusvideoListPtr->videoInfos.isEmpty())
            videoListPtr->updateLikeNumber(videoInfo.videoId, videoInfo.likeCount);




        emit updateLikeNum(likeCount);
    }
    this->deleteLater();
}

void PlayerPage::onUserAvatarBtnClicked()
{
    // 关闭当前窗口
    onQuitBtnClicked();
    // 让zdlPlayer切换页面
    ZDLPlayer::getInstance()->switchToUserInfoPage(videoInfo.userId);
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

    auto datacenter = model::DataCenter::getInstance();
    barrages =  datacenter->getBarrageData();

    // 获取当前登录用户的用户头像
    auto myselfInfo = datacenter->getMyselfInfo();
    if (myselfInfo){
        logUserAvatar = myselfInfo->userAvatarData;
    }
}

void PlayerPage::showBulletScreen()
{
    // 弹幕的开关关闭时，不显示弹幕
    if(!isBullet) return ;
    BulletScreenItem* bsItem = nullptr;
    // 1.获取当前playTime 点的所有弹幕
    QList<model::BarrageInfo> bulletscreen = barrages.value(mpvplayer->getCurPlayTime());


    // 获取当前登录用户的id
    auto dataceter = model::DataCenter::getInstance();
    auto myselfInfo = dataceter->getMyselfInfo();
    QString logUserId = myselfInfo->userId;

    // 2. 将弹幕显示出来
    int xTop, xMiddle, xBottom;
    xTop = xMiddle = xBottom = top->width();
    for (int i = 0; i < bulletscreen.size(); i++)
    {
        auto& bsInfo = bulletscreen[i];
        if (0 == i % 3)
        {
            // 显示在第一行
            bsItem = new BulletScreenItem(top);
            bsItem->setBulletScreenText(bsInfo.text);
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
            bsItem->setBulletScreenText(bsInfo.text);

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
            bsItem->setBulletScreenText(bsInfo.text);

            // 还需要给弹幕设置动画属性, 需要
            bsItem->setBulletScreenAnimation(xBottom + 2 * 18, duartion);
            // LOG() << bsInfo._playTime << ":" << bsInfo._text << ":" << bsItem->imageLabel->x();
            // 同一行间隔4个汉字，因为每个汉字的大小为18px
            xBottom += 4 * 18 + bsItem->width();
        }
        // 检测如果是当前用户发送的弹幕那么就需要希纳是头像
        if (bsInfo.userId == logUserId){
            bsItem->setBulletScreenIcon(makeCircleIcon(logUserAvatar, 13).pixmap(26, 26));
            // bsItem->setBulletScreenIcon(ui->userAvatar->icon().pixmap(26, 26));
        }
        bsItem->startAnimation();
    }
}

void PlayerPage::updateVideoInfoUI()
{
    // 设置标题
    ui->videoTitle->setText(videoInfo.videoTitle);

    // 昵称
    ui->userNickName->setText(videoInfo.nickName);

    //上传时间
    ui->loadupTime->setText(videoInfo.videoUpTime);
    // 点赞数
    ui->likeNum->setText(int2String(videoInfo.likeCount));
    // 播放数
    ui->playNum->setText(int2String(videoInfo.playCount));
    // 设置当前时间和播放时长
    QString curPlayTime = secondsToTime(0);
    auto totalTime = secondsToTime(videoInfo.videoDuration);
    ui->videoDuration->setText(curPlayTime + "/" + totalTime);

    // 视频描述信息
    ui->videoDesc->setText(videoInfo.videoDesc);
}

void PlayerPage::updatePlayNum()
{
    // 如果视频的状态是待审核状态就不需要点赞设置
    if (videoInfo.videoStatus == model::VideoStatus::waitForChecking){
        return ;
    }
    videoInfo.playCount++;
    ui->playNum->setText(int2String(videoInfo.playCount));

    //给服务器发送更新视频播放数的请求
    auto datacenter = model::DataCenter::getInstance();
    datacenter->setPlayNumberAsync(videoInfo.videoId);
    // 注意：更新datacenter中的视频列表中的播放次数，首先是首页然后是我的页面
    auto videoListPtr = datacenter->getVideoListPtr();
    videoListPtr->incrementPlayNum(videoInfo.videoId);
    // 我的视频列表
    auto uservideoListPtr = datacenter->getVideoListPtr();
    if (!uservideoListPtr->videoInfos.isEmpty())
        uservideoListPtr->incrementPlayNum(videoInfo.videoId);
    // 状态视频列表
    auto statusvideoListPtr = datacenter->getVideoListPtr();
    if (!statusvideoListPtr->videoInfos.isEmpty())
        statusvideoListPtr->incrementPlayNum(videoInfo.videoId);

    isUpdatePlayNum = true;

    emit incrementPlayNumber();
}


