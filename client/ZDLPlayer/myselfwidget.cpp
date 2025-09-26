#include "myselfwidget.h"
#include "ui_myselfwidget.h"
#include "videobox.h"
#include "util.h"
#include <QFileDialog>
#include <modifymyselfdialog.h>
#include "zdlplayer.h"
#include "./model/DataCenter.h"
MyselfWidget::MyselfWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MyselfWidget)
{

    ui->setupUi(this);
    initUi();
}

MyselfWidget::~MyselfWidget()
{
    delete ui;
}

void MyselfWidget::getMyselfInfo()
{
    auto dataCenter = model::DataCenter::getInstance();
    auto myselfInfoPtr = dataCenter->getMyselfInfo();
    if (!myselfInfoPtr){
        // 先获取当前用户的个人信息
        dataCenter->getMyselfInfo();

    }else{
        // 用户信息之前已经获取了，需要更新界面的数据

    }
}

void MyselfWidget::initUi()
{
#ifdef TEST_UI
    ui->attentionBtn->hide();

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
}

void MyselfWidget::hideWidget(bool isHide)
{

}

void MyselfWidget::onAvatarBtnClicked()
{
    LOG() << "进行头像修改相关操作！！！";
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
    // 3. 将图像数据设置成按钮图标
    ui->avatarbtn->setIcon(makeCircleIcon(fileData, ui->avatarbtn->width() / 2));
    // 4.将图片数据上传到服务器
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
    // 切换到上传视频页面
    emit switchUploadVideoPage(uploadPage);

}

void MyselfWidget::getMyselfInfoDone()
{
    // 先去获取用户数据
    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    // 根据当前用户角色类型，确定界面需要显示的空间角色
    if (myselfInfo->isTempUser()){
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


    }
    // 普通用户 或者 管理员
    hideWidget(false);
    // 2.更新截面数据

}
