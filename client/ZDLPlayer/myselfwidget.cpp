#include "myselfwidget.h"
#include "ui_myselfwidget.h"
#include "videobox.h"
#include "util.h"
#include <QFileDialog>
#include <modifymyselfdialog.h>
#include "zdlplayer.h"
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
    connect(ui->avatarbtn, &QPushButton::clicked, this, &MyselfWidget::onAvatarBtnClicked);
    connect(ui->setBtn, &QPushButton::clicked, this, &MyselfWidget::onSettingBtnClicked);
    connect(ui->uploadVideoBtn, &QPushButton::clicked, this, &MyselfWidget::onUploadBtnClicked);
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
