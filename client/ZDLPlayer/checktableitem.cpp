#include "checktableitem.h"
#include "ui_checktableitem.h"
#include "confirmdialog.h"
CheckTableItem::CheckTableItem(const model::VideoInfo& videoInfo, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CheckTableItem)
    ,videoInfo(videoInfo)
{
    ui->setupUi(this);
    // 设置视频用户Id, 设置用户昵称， 视频标题， 审核者名称
    ui->videoUserId->setText(videoInfo.userId);
    ui->nicknameLabel->setText(videoInfo.nickName);
    ui->videoTitleLabel->setText(videoInfo.videoTitle);

    // 根据视频的状态来设置审核者，未审核时审核者为--
    if (videoInfo.videoStatus == model::waitForChecking){
        ui->checkerLabel->setText("--");
    }else{
        ui->checkerLabel->setText(videoInfo.checkerName);
    }

    // 状态和操作按钮
    ui->operationBtn2->hide();
    ui->operationBtn->move(1186, 51);
    // 根据视频状态来设置状态按钮 以及 操作按钮
    switch (videoInfo.videoStatus) {
    case model::waitForChecking:{
        ui->statusBtn->setText("待审核");
        ui->operationBtn->setText("通过");
        ui->operationBtn->move(1156, 51);
        ui->operationBtn2->setText("驳回");
        ui->operationBtn2->show();
        break;
    }
    case model::putAway:{
        ui->statusBtn->setText("已审核");
        ui->operationBtn->setText("下架");
        break;
    }
    case model::discard:{
        ui->statusBtn->setText("已下架");
        ui->operationBtn->setText("上架");

        break;
    }
    case model::reject:{
        ui->statusBtn->setText("已驳回");
        ui->operationBtn->setText("--");
        break;
    }
    default:
        LOG() << "视频状态位置";
        break;
    }
    initStyleSheet();
    ui->statusBtn->setStyleSheet(styleSheet[ui->statusBtn->text()]);
    ui->operationBtn->setStyleSheet(styleSheet[ui->operationBtn->text()]);
    ui->operationBtn2->setStyleSheet(styleSheet[ui->operationBtn2->text()]);
    // 视频封面图
    auto datacenter = model::DataCenter::getInstance();
    connect(datacenter, &model::DataCenter::downLoadPhotoDone, this, [=](const QString& photoFile, QByteArray imageData){
        if (photoFile != videoInfo.photoFileId){
            return ;
        }

        // 将视频封面图更新到界面
        QPixmap pixmap;
        pixmap.loadFromData(imageData);
        pixmap = pixmap.scaled(ui->videoBtn->size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        ui->videoBtn->setIcon(QIcon(pixmap));
    });

    datacenter->downLoadPhotoAsync(videoInfo.photoFileId);

    // 点击视频按钮播放视频
    connect(ui->videoBtn, &QPushButton::clicked, this, &CheckTableItem::onVideoBtnClicked);
    // 两个操作按钮的槽函数设置
    connect(ui->operationBtn, &QPushButton::clicked, this, &CheckTableItem::onOperatorBtnClicked);
    connect(ui->operationBtn2, &QPushButton::clicked, this, &CheckTableItem::onOperator2BtnClicked);
}

CheckTableItem::~CheckTableItem()
{
    delete ui;
}

void CheckTableItem::initStyleSheet()
{
    styleSheet["待审核"] = "#statusBtn{"
                           "border:none;"
                           "background-color:#fff0e6;"
                           "font-size:12px;"
                           "color:#fe964a;"
                           "border-radius:10px;"
                           ""
                           "}";
    styleSheet["通过"] = "#operationBtn{"
                           "border:none;"
                           "font-size:14px;"
                           "color:#3686ff;"
                           ""
                           "}";
    styleSheet["驳回"] = "#operationBtn2{"
                           "border:none;"
                           "font-size:14px;"
                           "color:#fd6a6a;"
                           ""
                           "}";
    styleSheet["已审核"] = "#statusBtn{"
                           "border:none;"
                           "background-color:#ebf3ff;"
                           "font-size:12px;"
                           "color:#3686ff;"
                           "border-radius:10px;"
                           ""
                           "}";
    styleSheet["下架"] = "#operationBtn{"
                           "border:none;"
                           "font-size:14px;"
                           "color:#fd6a6a;"
                           "}";
    styleSheet["已下架"] = "#statusBtn{"
                           "border:none;"
                           "background-color:#fff0f0;"
                           "font-size:12px;"
                           "color:#fd6a6a;"
                           "border-radius:10px;"
                           ""
                           "}";
    styleSheet["上架"] = "#operationBtn{"
                         "border:none;"
                         "font-size:14px;"
                         "color:#3eceff;"
                         "}";
    styleSheet["已驳回"] = "#statusBtn{"
                           "border:none;"
                           "background-color:#fff0e6;"
                           "font-size:12px;"
                           "color:#ef964a;"
                           "border-radius:10px;"
                           ""
                           "}";
    styleSheet["--"] = "#operationBtn{"
                         "border:none;"
                         "font-size:14px;"
                         "color:#222222;"
                         "}";
}

void CheckTableItem::onVideoBtnClicked()
{
    // 播放视频
    playerPage = new PlayerPage(videoInfo);
    // 设置用户头像
    if (videoInfo.userAvatarId.isEmpty()){
        // 加载默认的头像
        userAvatar.loadFromData(loadFileToByteArray(":/images/myself/defaultAvatar.png"));
        playerPage->setUserAvatar(userAvatar);
    }else{
        // 用户已经设置头像了
        auto datacenter = model::DataCenter::getInstance();
        connect(datacenter, &model::DataCenter::downLoadPhotoDone, this, [=](const QString& avatarId, QByteArray avatarData){
            if (avatarId != videoInfo.userAvatarId) return ;
            userAvatar.loadFromData(avatarData);
            playerPage->setUserAvatar(userAvatar);

        });
        datacenter->downLoadPhotoAsync(videoInfo.userAvatarId);
    }
    playerPage->show();
    playerPage->startPlaying();
}

void CheckTableItem::onOperatorBtnClicked()
{
    // 操作按钮，操作按钮上的文本可能是： 通过，待审核，上架，下架
    QString btnText = ui->operationBtn->text();
    auto datacenter = model::DataCenter::getInstance();
    ConfirmDialog* confirmDlg = new ConfirmDialog();

    auto videoStatus = static_cast<model::VideoStatus>(videoInfo.videoStatus);

    if ("通过" == btnText){
        confirmDlg->setText("确定审核通过么？");
        confirmDlg->exec();
        if (confirmDlg->isConfirm()){
            // 视频审核成功， 更近UI界面 发送视频审核请求
            ui->statusBtn->setText("已审核");
            ui->operationBtn->setText("下架");
            ui->operationBtn2->hide();
            ui->operationBtn->move(1186, 51);
            videoStatus = model::VideoStatus::putAway;
            datacenter->checkVideoAsync(videoInfo.videoId, true);
        }
    }else if ("上架" == btnText){
        confirmDlg->setText("确定上架视频么？");
        confirmDlg->exec();
        if (confirmDlg->isConfirm()){
            // 视频上架成功
            ui->statusBtn->setText("已审核");
            ui->operationBtn->setText("下架");
            ui->operationBtn2->hide();
            ui->operationBtn->move(1186, 51);
            videoStatus = model::VideoStatus::putAway;
            datacenter->saleVideoAsync(videoInfo.videoId);
        }
    }else if ("下架" == btnText){
        confirmDlg->setText("确定下架视频么？");
        confirmDlg->exec();
        if (confirmDlg->isConfirm()){
            // 视频下架成功
            ui->statusBtn->setText("已下架");
            ui->operationBtn->setText("上架");
            ui->operationBtn2->hide();
            ui->operationBtn->move(1186, 51);
            videoStatus = model::VideoStatus::discard;
            datacenter->discardVideoAsync(videoInfo.videoId);
        }
    }else if ("--" == btnText){
        LOG() << "视频已经下架，无需进行任何操作";
    }else{
        LOG() << "未知操作";
    }
    // 修改 checkerTableItem 中对应的视频信息
    ui->statusBtn->setStyleSheet(styleSheet[ui->statusBtn->text()]);
    ui->operationBtn->setStyleSheet(styleSheet[ui->operationBtn->text()]);
    ui->operationBtn2->setStyleSheet(styleSheet[ui->operationBtn2->text()]);
    auto myselfInfo = datacenter->getMyselfInfo();
    ui->checkerLabel->setText(myselfInfo->nickName);
    videoInfo.videoStatus = videoStatus;
    videoInfo.checkerId = myselfInfo->userId;
    videoInfo.checkerName = myselfInfo->nickName;
    videoInfo.checkerAvatar = myselfInfo->avatarFileId;
    // 修改datacenter中的审核信息
    auto statusVideoList = datacenter->getStatusVideoList();
    statusVideoList->updateVideoCheckInfo(
        videoInfo.videoId, videoStatus,
        myselfInfo->nickName, myselfInfo->userId,
       myselfInfo->avatarFileId);

    delete confirmDlg;
}

void CheckTableItem::onOperator2BtnClicked()
{
    auto datacenter = model::DataCenter::getInstance();
    ConfirmDialog* confirmDlg = new ConfirmDialog();
    confirmDlg->setText("确认驳回视频么？");
    confirmDlg->exec();
    if (confirmDlg->isConfirm()){
        ui->statusBtn->setText("已驳回");
        ui->operationBtn->setText("--");
        ui->operationBtn->move(1186, 51);
        ui->operationBtn2->hide();

        // 修改 checkerTableItem 中对应的视频信息
        ui->statusBtn->setStyleSheet(styleSheet[ui->statusBtn->text()]);
        ui->operationBtn->setStyleSheet(styleSheet[ui->operationBtn->text()]);
        ui->operationBtn2->setStyleSheet(styleSheet[ui->operationBtn2->text()]);
        auto myselfInfo = datacenter->getMyselfInfo();
        ui->checkerLabel->setText(myselfInfo->nickName);
        videoInfo.videoStatus = model::VideoStatus::reject;
        videoInfo.checkerId = myselfInfo->userId;
        videoInfo.checkerName = myselfInfo->nickName;
        videoInfo.checkerAvatar = myselfInfo->avatarFileId;
        // 修改datacenter中的审核信息
        auto statusVideoList = datacenter->getStatusVideoList();
        statusVideoList->updateVideoCheckInfo(
            videoInfo.videoId, model::VideoStatus::reject,
            myselfInfo->nickName, myselfInfo->userId,
            myselfInfo->avatarFileId);

        datacenter->checkVideoAsync(videoInfo.videoId, false);

    }
        delete confirmDlg;
}

