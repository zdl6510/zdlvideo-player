#include "checktableitem.h"
#include "ui_checktableitem.h"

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
    styleSheet["上架"] = "#operationBtn{"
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

}

void CheckTableItem::onOperationBtnClicked()
{

}
