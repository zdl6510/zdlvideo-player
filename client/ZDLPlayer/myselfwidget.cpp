#include "myselfwidget.h"
#include "ui_myselfwidget.h"
#include "videobox.h"
#include "util.h"
#include <QFileDialog>
#include <modifymyselfdialog.h>
#include "zdlplayer.h"
#include "./model/DataCenter.h"
#include "toast.h"
#include "confirmdialog.h"
//////////////////// AttentionButton类///////////////////////////
AttentionButton::AttentionButton(QWidget *parent):
    QPushButton(parent)
{
    // 开始构建AttentionBtn
    changeStatus(isAtentionStatus);
}

bool AttentionButton::isAttention() const
{
    return isAtentionStatus;
}

void AttentionButton::changeStatus(bool isattentioned)
{
    // 根据关注状态调整按钮样式
    this->isAtentionStatus = isattentioned;
    if (isAtentionStatus)
    {
        this->setText("已关注");
        this->setStyleSheet("QPushButton{"
                            "background-color:transparent;"
                            "color:#3ecefe;"
                            "border-radius:4px;"
                            "border:1px solid #3ecefe;"
                            "padding-left: 13px;"
                            "padding-right:14px;"
                            "}");
        // 设置按钮上的图标
        this->setIconSize(QSize(24, 24));
        this->setIcon(QIcon(":/images/myself/guanzhu.png"));
    }else{
        this->setText("关注");
        this->setStyleSheet("QPushButton{"
                            "background-color:#3ecefe;"
                            "color:#ffffff;"
                            "border-radius:4px;"
                            "border:none;"
                            ""
                            "}");
        // 取消图标
        this->setIcon(QIcon());
    }
}
//////////////////// MyselfWidget 类///////////////////////////
MyselfWidget::MyselfWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MyselfWidget)
{

    ui->setupUi(this);
    initUi();
}

MyselfWidget::~MyselfWidget()
{
    delete login;
    delete ui;
}

void MyselfWidget::getMyselfInfo()
{
    auto dataCenter = model::DataCenter::getInstance();
    auto myselfInfoPtr = dataCenter->getMyselfInfo();
    if (!myselfInfoPtr){
        // 先获取当前用户的个人信息
        dataCenter->getMyselfInfoAsync();

    }
    else
    // 用户信息之前已经获取了，需要更新界面的数据
    getMyselfInfoDone();

}

void MyselfWidget::loadMyself()
{
    // 让这个用户获取个人信息
    getMyselfInfo();
    userId = "";
    // 加载个人视频
    getUserVideoList("", 1);

    // 切换个人模式，即允许用户修改头像
    ui->avatarbtn->changeMode(true);
    ui->avatarbtn->setEnabled(true);

}

void MyselfWidget::getOtherUserInfo(const QString &userId)
{
    // 给服务器发送获取其他用户信息的请求
    auto datacenter = model::DataCenter::getInstance();
    datacenter->getOtherUserInfoAsync(userId);
}

void MyselfWidget::loadOtherUser(const QString &otherUserId)
{
    // 加载其他用户的个人信息
    getOtherUserInfo(otherUserId);
    userId = otherUserId;
    // 加载其他用户的视频列表
    getUserVideoList(otherUserId, 1);
    // 切换到其他用户模式
    ui->avatarbtn->changeMode(false);
    ui->avatarbtn->setEnabled(false);
}
void MyselfWidget::getOtherUserInfoDone()
{
    // 1. 界面控件的显示隐藏处理
    hideWidget(false);
    // 2. 隐藏，设置用户信息按钮、退出登录按钮，上传按钮
    ui->setBtn->hide();
    ui->quitBtn->hide();
    ui->uploadVideoBtn->hide();
    ui->avatarbtn->setEnabled(false);
    ui->nicknameBtn->setEnabled(false);
    // 2. 获取其他用户的信息
    auto datacenter = model::DataCenter::getInstance();
    auto otherUserInfo = datacenter->getOtherInfo();

    // 3. 更新截面数据
    // 设置昵称粉丝数、关注数、点赞数、播放数
    ui->nicknameBtn->setText(otherUserInfo->nickName);
    ui->attentionCountLabel->setText(int2String2(otherUserInfo->followedCount));
    ui->fansCountLabel->setText(int2String2(otherUserInfo->followerCount));
    ui->playCountLabel->setText(int2String2(otherUserInfo->playCount));
    ui->likeCountLabel->setText(int2String2(otherUserInfo->likeCount));
    // 设置关注按钮的状态， 如果在播放视频的时候点击的用户是自己那么就不需要显示关注按钮
    auto myselfInfo = datacenter->getMyselfInfo();
    if (otherUserInfo->userId == myselfInfo->userId) ui->attentionBtn->hide();
    else {
        ui->attentionBtn->show();
        ui->attentionBtn->changeStatus(otherUserInfo->isFollwoing);
    }
    // 关注按钮的状态
    ui->attentionBtn->changeStatus(otherUserInfo->isFollwoing == 1);
    ui->myVideoLabel->setText("TA的视频");
    // 更新用户头像
    if (otherUserInfo->avatarFileId.isEmpty()){
        ui->avatarbtn->setIcon(QIcon(":/images/myself/defaultAvatar.png"));
    }else{
        datacenter->downLoadPhotoAsync(otherUserInfo->avatarFileId);
    }
}

void MyselfWidget::onAttentionBtnClicked()
{
    // 注意：如果当前用户是临时用户，临时用户是不能去关注其他人的
    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    if (myselfInfo->isTempUser()){
        Toast::showMessage("请先登录或注册", login);
        return ;
    }
    bool isAttentioned = ui->attentionBtn->isAttention();
    ui->attentionBtn->changeStatus(!isAttentioned);

    // 通知服务器修改用户是否被关注的信息
    auto otherUserInfo = datacenter->getOtherInfo();
    if (otherUserInfo == nullptr){
        Toast::showMessage("您所关注的用户不存在!!");
        return ;
    }

    if (!isAttentioned){
        datacenter->newAttentionAsync(otherUserInfo->userId);
    }else{
        datacenter->delAttentionAsync(otherUserInfo->userId);
    }
}

void MyselfWidget::newAttention(const QString &userId)
{
    auto datacenter = model::DataCenter::getInstance();
    auto otherUserInfo = datacenter->getOtherInfo();

    // 更新界面
    int64_t attention = otherUserInfo->followerCount + 1;
    ui->fansCountLabel->setText(int2String2(attention));
    // 跟新datacenter
    otherUserInfo->followerCount = attention;

    // 增加当前用户的用户关注数
    auto myselfInfo = datacenter->getMyselfInfo();
    myselfInfo->followedCount++;
}

void MyselfWidget::delAttention(const QString &userId)
{
    auto datacenter = model::DataCenter::getInstance();
    auto otherUserInfo = datacenter->getOtherInfo();

    // 更新界面
    int64_t attention = otherUserInfo->followerCount - 1;
    ui->fansCountLabel->setText(int2String2(attention));
    // 跟新datacenter
    otherUserInfo->followerCount = attention;

    // 减少当前用户的用户关注数
    auto myselfInfo = datacenter->getMyselfInfo();
    myselfInfo->followedCount--;

}

void MyselfWidget::onNickNameBtnClicked()
{
    // 如果当前用户显示登录窗口
    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    if (myselfInfo->isTempUser())
    {
        login->reset();
        login->show();
    }
}

void MyselfWidget::onQuitBtnClicked()
{
    // 显示取消对话框
    ConfirmDialog confirmDlg;
    confirmDlg.setText("确认登录么？");
    confirmDlg.exec();

    // 如果用户选择确定退出
    if (confirmDlg.isConfirm())
    {
        // 给服务器发送退出登录的请求
        auto datacenter = model::DataCenter::getInstance();
        datacenter->logoutAsync();
    }
}

void MyselfWidget::logoutDone()
{
    // 清空界面上的数据, 以及datacenter上的数据
    clearVideoList();
    auto datacenter = model::DataCenter::getInstance();
    datacenter->getVideoListPtr()->clearVideoList();

    // 将当前用户设置为临时用户
    datacenter->bulidTempUserInfo();
    loadMyself();

    // 注意界面上的系统界面和按钮要隐藏
    ZDLPlayer::getInstance()->showSystemPageBtn(false);
}

void MyselfWidget::setNicknameDone(const QString &nickname)
{
    // 修改界面上的昵称
    ui->nicknameBtn->setText(nickname);
    ui->nicknameBtn->adjustSize();
    auto rect = ui->nicknameBtn->geometry();
    ui->setBtn->move(rect.x() + ui->nicknameBtn->width() + 8, rect.y());
    // 修改datacenter中的数据
    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    myselfInfo->nickName = nickname;
}
void MyselfWidget::initUi()
{
    ui->attentionBtn->hide();
    login = new Login();
    ui->layout->setAlignment(Qt::AlignTop | Qt::AlignLeft);;
#ifndef TEST_UI

    //往视屏区域添加 videoBox
    int resourceId = 10000;
    for (int i = 0; i < 20; i++)
    {
        model::VideoInfo videoInfo;
        resourceId++;
        videoInfo.userAvatarId = "";
        videoInfo.photoFileId = QString::number(resourceId++);
        videoInfo.videoFileId = QString::number(resourceId++);
        videoInfo.likeCount = 1224;
        videoInfo.playCount = 234534;
        videoInfo.videoTitle = "我的";
        videoInfo.videoDuration = 10;
        videoInfo.videoUpTime = "9-19 12:35:43";
        videoInfo.nickName = "用户昵称";
        VideoBox* videobox = new VideoBox(videoInfo);
        ui->layout->addWidget(videobox, i / 4, i % 4);
    }
#endif
    initSlots();
}

void MyselfWidget::initSlots()
{
    connect(ui->avatarbtn, &QPushButton::clicked, this, &MyselfWidget::onAvatarBtnClicked);
    connect(ui->setBtn, &QPushButton::clicked, this, &MyselfWidget::onSettingBtnClicked);
    connect(ui->uploadVideoBtn, &QPushButton::clicked, this, &MyselfWidget::onUploadBtnClicked);
    // 绑定获取用户信息成功的信号槽
    auto dataCenter = model::DataCenter::getInstance();
    connect(dataCenter, &model::DataCenter::getMyselfInfoDone, this, &MyselfWidget::getMyselfInfoDone);
    // 绑定用户头像获取成功后的槽函数
    connect(dataCenter, &model::DataCenter::downLoadPhotoDone, this, &MyselfWidget::getAvatarDone);
    // 上传用户头像
    connect(dataCenter, &model::DataCenter::uploadPhotoDone, this, &MyselfWidget::uploadAvatarDone1);
    // 修改用户的头像成功
    connect(dataCenter, &model::DataCenter::setAvatarDone, this, &MyselfWidget::uploadAvatarDone2);
    // 获取用户列表成功
    connect(dataCenter, &model::DataCenter::getUserVideoListDone, this, &MyselfWidget::getUserListDone);
    // 垂直滚动条滑动到底部
    connect(ui->scrollArea->verticalScrollBar(), &QScrollBar::valueChanged, this, &MyselfWidget::onScrollAreaValueChanged);
    // 删除视频成功
    connect(dataCenter, &model::DataCenter::deleteVideoDone, this, &MyselfWidget::deleteVideoDone);
    // 获取其他用户信息成功
    connect(dataCenter, &model::DataCenter::getOtherUserInfoDone, this, &MyselfWidget::getOtherUserInfoDone);
    // 绑定关注按钮的点击槽函数
    connect(ui->attentionBtn, &QPushButton::clicked, this, &MyselfWidget::onAttentionBtnClicked);
    // 关注用户
    connect(dataCenter, &model::DataCenter::newAttentionDone, this, &MyselfWidget::newAttention);
    // 取消关注用户
    connect(dataCenter, &model::DataCenter::delAttentionDone, this, &MyselfWidget::delAttention);
    // 昵称按钮点击
    connect(ui->nicknameBtn, &QPushButton::clicked, this, &MyselfWidget::onNickNameBtnClicked);
    // 退出按钮按下
    connect(ui->quitBtn, &QPushButton::clicked, this, &MyselfWidget::onQuitBtnClicked);
    // 短信登录成功
    connect(login, &Login::loginSuccess, this, [=](){
        // dataCenter->getMyselfInfoAsync();
        //此时我们需要重新加载 个人用户的信息 清空之前临时用户的信息
        dataCenter->clearUserInfo();
        loadMyself();
    });

    // 退出登录信号的绑定
    connect(dataCenter, &model::DataCenter::logoutDone, this, &MyselfWidget::logoutDone);

    connect(dataCenter, &model::DataCenter::setPasswdDone, this, [=](){
        LOG() << "修改密码成功";
    });

    // 修改昵称成功
    connect(dataCenter, &model::DataCenter::setNicknameDone, this, &MyselfWidget::setNicknameDone);
}

void MyselfWidget::hideWidget(bool isHide)
{
    // 临时用户需要隐藏界面上的控件， 非临时用户就不需要
    if (isHide){
        ui->attentionBtn->hide();
        ui->attentionCountLabel->hide();
        ui->attentionCountLabel->hide();
        ui->fansCountLabel->hide();
        ui->fansLabel->hide();
        ui->likeCountLabel->hide();
        ui->likeLabel->hide();
        ui->playCountLabel->hide();
        ui->playLabel->hide();
        ui->setBtn->hide();
        ui->quitBtn->hide();
        ui->uploadVideoBtn->hide();
        ui->scrollArea->hide();
        ui->titleBar->hide();
        ui->attentionLabel->hide();
    }else{
        ui->attentionBtn->show();
        ui->attentionLabel->show();
        ui->attentionCountLabel->show();
        ui->fansCountLabel->show();
        ui->fansLabel->show();
        ui->likeCountLabel->show();
        ui->likeLabel->show();
        ui->playCountLabel->show();
        ui->playLabel->show();
        ui->setBtn->show();
        ui->quitBtn->show();
        ui->uploadVideoBtn->show();
        ui->scrollArea->show();
        ui->titleBar->show();
    }

}

void MyselfWidget::getUserVideoList(const QString &userId, int pageIndex)
{
    auto datacenter = model::DataCenter::getInstance();
    auto userVideoList = datacenter->getUserVideoList();
    // 如果获取的是第一页的视频，讲解面信息 以及 datacenter中的保存信息视频全部清空！！！
    if (pageIndex == 1){
        // 清空 datacenter中的用户数据
        userVideoList->clearVideoList();
        // 清空界面中的视频数据

    }

    datacenter->getUserVideoListAsync(userId, pageIndex, model::VideoStatus::noStatus, "mypage");

    // pageIndex + 1， 在获取下一页视频的时候就可以直接使用videoList中的 pageindex
    userVideoList->setPageIndex(pageIndex + 1);
}

void MyselfWidget::getUserListDone(const QString &userId, const QString& whichPage)
{
    if (whichPage != "mypage") return ;
    auto datacenter = model::DataCenter::getInstance();
    auto userVideoList = datacenter->getUserVideoList();
    // 清理之前的视频
    clearVideoList();
    const int rowCount = 4;
    for (int i = ui->layout->count(); i < userVideoList->getVideoCount(); ++i)
    {
        int row = i / rowCount;
        int col = i % rowCount;
        VideoBox* videoBox = new VideoBox(userVideoList->videoInfos[i]);
        ui->layout->addWidget(videoBox, row, col);

        // 在这里设置 更多按钮是否需要显示， 是当前的登陆用户获取列表
        if (userId.isEmpty()){
            videoBox->showMoreBtn(true);
            // 绑定删除信号
            connect(videoBox, &VideoBox::deleteVideo, this, &MyselfWidget::deleteVideo);
        }
    }

    repaint();
}

void MyselfWidget::onScrollAreaValueChanged(int value)
{
    if (value == ui->scrollArea->verticalScrollBar()->maximum())
    {
        auto datacenter = model::DataCenter::getInstance();
        auto userVideoList = datacenter->getUserVideoList();
        datacenter->getUserVideoListAsync(userId, userVideoList->getPageIndex(), model::putAway, "mypage");
        userVideoList->setPageIndex(userVideoList->getPageIndex() + 1);
    }
}

void MyselfWidget::deleteVideo(const QString &videoId)
{
    auto datacenter = model::DataCenter::getInstance();
    datacenter->deleteVideoAsync(videoId);
}

void MyselfWidget::deleteVideoDone(const QString &videoId)
{

    LOG() << "删除视频成功， videoId = " << videoId;
    getUserVideoList("", 1);
}




void MyselfWidget::clearVideoList()
{
    auto videoBox = ui->layout->takeAt(0);
    if (videoBox){
        delete videoBox->widget();
        delete videoBox;
    }

    while (nullptr != (videoBox = ui->layout->takeAt(0)))
    {
        delete videoBox->widget();
        delete videoBox;
    }
}

void MyselfWidget::onAvatarBtnClicked()
{
    // 注意： 临时用户不能通过点击头像按钮的方式来修改头像
    auto datacenter = model::DataCenter::getInstance();
    if (datacenter->getMyselfInfo()->isTempUser()){
        Toast::showMessage("请先登录，登陆之后才可以修改头像");
        return ;
    }

    // 1.弹出对话框，从本地磁盘选取图片作为头像
    QString filePath = QFileDialog::getOpenFileName(nullptr,"修改头像", "", tr("Images(*.png *.jpg)"));
    if (filePath.isEmpty())
    {
        LOG() << "取消选择头像";
        return ;
    }
    LOG() << filePath;
    // 2. 获取头像数据
    auto fileData = loadFileToByteArray(filePath);
    if (fileData.isEmpty())
    {
        LOG() << "get file data error";
        return ;
    }
    // // 3. 将图像数据设置成按钮图标
    // ui->avatarbtn->setIcon(makeCircleIcon(fileData, ui->avatarbtn->width() / 2));
    // 4.将图片数据上传到服务器
    datacenter = model::DataCenter::getInstance();
    datacenter->uploadPhotoAsync(fileData, ui->avatarbtn);
}

void MyselfWidget::onSettingBtnClicked()
{
    auto dlg = new ModifyMyselfDialog();
    dlg->exec();
    delete dlg;
}

void MyselfWidget::onUploadBtnClicked()
{
    // 弹出打开文件对话框,让用户选择想要上传的视频
    // 弹出对话框后需要进行，筛选文件的类型
    QString fileName = QFileDialog::getOpenFileName(nullptr, "上传视频", "", tr("Video (*.mp4 *.rmvb *.avi *mov)"));
    if (fileName.isEmpty())
    {
        LOG() << "取消文件上传";
        return ;
    }
    LOG() << fileName;
    // 检测视频的大小,上传的大小不超过 4G
    QFileInfo fileInfo(fileName);
    auto fileSize = fileInfo.size();
    if (fileSize > std::pow(1024, 3) * 4)
    {
        LOG() << "视频大小必须小于4G";
        return ;
    }
    // 上传视频
    auto datacenter = model::DataCenter::getInstance();
    datacenter->uploadVideoAsync(fileName);

    // 切换到上传视频页面
    emit switchUploadVideoPage(uploadPage, fileName);

}

void MyselfWidget::getMyselfInfoDone()
{
    // 先去获取用户数据
    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    // 根据当前用户角色类型，确定界面需要显示的空间角色
    if (myselfInfo->isTempUser()){
        LOG() << "现在是临时用户登陆";
        // 当前用户是临时用户
        hideWidget(true);
        ui->avatarbtn->setIcon(QIcon(":/images/myself/defaultAvatar.png"));
        ui->avatarbtn->setEnabled(false);
        ui->nicknameBtn->setText("点击登录");
        // 修改用户昵称，如果用户昵称比较短，想要让按钮宽度跟随文本的宽度进行调整
        ui->nicknameBtn->adjustSize();
        ui->nicknameBtn->setEnabled(true);
        return ;
    }else if (myselfInfo->isBUser()){
        // 该用户为B端用户: 管理员，超级管理员，需要显示系统切换页面
        // bitPlayer
        LOG() << "该用户为B端用户: 管理员，超级管理员，需要显示系统切换页面";
        auto zdlPlayer = ZDLPlayer::getInstance();
        zdlPlayer->showSystemPageBtn(true);

    }
    // 普通用户 或者 管理员
    LOG() << "普通用户 或者 管理员";
    hideWidget(false);
    // 2.更新截面数据
    // 设置用户昵称
    ui->nicknameBtn->setText(myselfInfo->nickName);
    ui->nicknameBtn->adjustSize();
    ui->nicknameBtn->setEnabled(false);
    // 根据昵称文本的长度，让设置按钮紧随其后
    auto rect = ui->nicknameBtn->geometry();
    ui->setBtn->move(rect.x() + rect.width() + 8, ui->setBtn->geometry().y());

    // 设置关注是，粉丝数， 播放数， 点赞数
    ui->attentionCountLabel->setText(int2String2(myselfInfo->followedCount));
    ui->fansCountLabel->setText(int2String2(myselfInfo->followerCount));
    ui->likeCountLabel->setText(int2String2(myselfInfo->likeCount));
    ui->playCountLabel->setText(int2String2(myselfInfo->playCount));

    // 3. 设置用户头像
    if (myselfInfo->avatarFileId.isEmpty())
    {
        ui->avatarbtn->setIcon(QIcon(":/images/myself/defaultAvatar.png"));
        myselfInfo->userAvatarData = loadFileToByteArray(":/images/myself/defaultAvatar.png");
    }else{
        datacenter->downLoadPhotoAsync(myselfInfo->avatarFileId);
    }
    // 隐藏关注按钮，允许头像按钮点击，修改我的视频
    ui->avatarbtn->setEnabled(true);
    ui->attentionBtn->hide();
    ui->myVideoLabel->setText("我的视频");

}

void MyselfWidget::getAvatarDone(const QString &fileId, const QByteArray &avatarData)
{
    // 现在获取的是当前用户的头像
    auto myself = model::DataCenter::getInstance()->getMyselfInfo();
    if (myself && fileId == myself->avatarFileId){
        ui->avatarbtn->setIcon(makeCircleIcon(avatarData, ui->avatarbtn->width() / 2));
        myself->userAvatarData = avatarData;
    }
    // 设置其他用户头像
    auto otherUserInfo = model::DataCenter::getInstance()->getOtherInfo();
    if (otherUserInfo && otherUserInfo->avatarFileId == fileId)
    {
        ui->avatarbtn->setIcon(makeCircleIcon(avatarData, ui->avatarbtn->width() / 2));
    }
}

void MyselfWidget::uploadAvatarDone1(const QString &fileId, QWidget* whichPage)
{
    if (whichPage != ui->avatarbtn){
        return ;
    }
    // 上传图片已经成功，此时需要使用fileId修稿服务器上的用户信息上的头像Id;
    // 发送修改用户头像的id的请求
    auto datacenter = model::DataCenter::getInstance();
    datacenter->setAvatarAsync(fileId);

}

void MyselfWidget::uploadAvatarDone2()
{
    // 重新通过用户的头像 fileId 获取头像 ，头像 获取成功之后重新设置
    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    datacenter->downLoadPhotoAsync(myselfInfo->avatarFileId);
}

