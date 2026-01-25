#include "uploadvideopage.h"
#include "ui_uploadvideopage.h"
#include "zdlplayer.h"
#include <QFileDialog>
#include "util.h"

UploadVideoPage::UploadVideoPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::UploadVideoPage)
{
    ui->setupUi(this);
    // 获取所有的分类数据
    auto datacenter = model::DataCenter::getInstance();
    auto kindAndTags = datacenter->getKindAndTagClassPtr();
    ui->kinds->addItems(kindAndTags->getAllKinds());
    ui->kinds->setCurrentIndex(-1);

    // 默认情况下，将上传视频的图标隐藏，待上传视频成功之后再显示
    ui->downIcon->hide();
    connect(ui->commitBtn, &QPushButton::clicked, this, &UploadVideoPage::onCommitBtnClicked);
    connect(ui->vidoeTitle, &QLineEdit::textChanged, this, &UploadVideoPage::onLineEditTextChanged);
    connect(ui->plainTextEdit, &QPlainTextEdit::textChanged, this, &UploadVideoPage::onPlainEditTextChanged);
    connect(ui->changeBtn, &QPushButton::clicked, this, &UploadVideoPage::onChangeBtnClicked);
    connect(ui->kinds, &QComboBox::currentTextChanged, this, &UploadVideoPage::onUpdataTags);
    // 上传视频✅
    connect(datacenter, &model::DataCenter::uploadVideoDone, this,
            &UploadVideoPage::onUploadVideoDone);
    // 上传图片完成
    connect(datacenter, &model::DataCenter::uploadPhotoDone, this, [=](const QString photoId, QWidget* whichPage){
        if (whichPage != ui->imageLabel) return ;
        // 上传成功
        coverImageId = photoId;
        isUploadPhotoOk = true;
    });

    // 上传视频信息成功的信号
    connect(datacenter, &model::DataCenter::uploadVideoDescDone, this, [=](){
        // 清空之前在上传界面上留下的操作
        resetPage();
        // 切换回我的界面
        emit switchMyselfPage(mypage);
    });
}

UploadVideoPage::~UploadVideoPage()
{
    delete ui;
}

void UploadVideoPage::setVideoTitle(const QString &videoPath)
{
    // 从文件路径中截取文件名称
    // D:/wor/abc/111.mp4
    this->videoPath = videoPath;
    auto start = videoPath.lastIndexOf('/') + 1;
    QString videoTitle = videoPath.mid(start);
    ui->vidoeTitle->setText(videoTitle);
    ui->fileName->setText(videoTitle);

}

void UploadVideoPage::onCommitBtnClicked()
{
    if (!isUploadVideoOk){
        Toast::showMessage("等待视频上成功");
        return ;
    }
    if (!isUploadPhotoOk){
        Toast::showMessage("等待视频封面图上传完成");
        return ;
    }

    if (!isDurationOk){
        Toast::showMessage("等待视频总时长信息上传完成");
        return ;
    }
    // 将页面中的视频信息上传到服务器
    // 构建视频上传的结构体
    model::videoDesc videoDesc;
    videoDesc.videoFileId = videoFileId;
    videoDesc.videoTitle = ui->vidoeTitle->text();
    videoDesc.photoFileId = coverImageId;
    videoDesc.videoDesc = ui->plainTextEdit->toPlainText();
    videoDesc.kind = ui->kinds->currentText();
    videoDesc.duration = this->duration;
    QList<QPushButton*> tagBtns = ui->tagContent->findChildren<QPushButton*>();
    for (auto& tagBtn : tagBtns){
        if (tagBtn->isChecked() == false) continue;
        QString tagText = tagBtn->text();
        videoDesc.tags.append(tagText);
    }
    if (videoDesc.tags.size() > 5){
        Toast::showMessage("最多只能选择5个标签");
        return ;
    }

    // 给服务器发送请求
    auto  datacenter = model::DataCenter::getInstance();
    datacenter->uploadVideoDescAsync(videoDesc);

}

void UploadVideoPage::onLineEditTextChanged(const QString &text)
{
    // LOG() << text;
    // 先要从wordleftz中得到最大的字符数目
    QString wordLeftText = ui->wordLeft->text();
    // 6/80
    int linePos = wordLeftText.indexOf("/");
    int totalCont = wordLeftText.mid(linePos + 1).toInt();
    // 检测text中的字数是否超过了 wordleft中的字数，如果没有就将text的长度和最大的字数拼接起来
    int wordCount = text.length();
    if (wordCount <= totalCont)
    {
        ui->wordLeft->setText(QString::number(wordCount) + "/" + QString::number(totalCont));
    }
    else
    {
        LOG() << "视频标题超过80字";
        // todo:: 这个地方的逻辑有问题
        ui->vidoeTitle->setText(text.mid(0, totalCont));
    }
}

void UploadVideoPage::onPlainEditTextChanged()
{
    // 获取plaintextedit的文本
    auto text = ui->plainTextEdit->toPlainText();
    int wordCount = text.length();

    // 获取最大的字数
    QString wordLeft = ui->briefLeftWord->text();
    int linePos = wordLeft.indexOf('/');
    int totalCount = wordLeft.mid(linePos + 1).toInt();
    // 检测文本的总数是否超过了最大的长度
    if (wordCount <= totalCount)
    {
        ui->briefLeftWord->setText(QString::number(wordCount) + "/" + QString::number((totalCount)));
    }
    else
    {
        ui->plainTextEdit->setPlainText(text.mid(0, totalCount));
        // 设置滚动条一直在底部
        auto cursor = ui->plainTextEdit->textCursor();
        // end 将文本移动到文本的末尾， moveAnchor 在进行光标移动的时候不会再进行选取
        cursor.movePosition(QTextCursor::End, QTextCursor::MoveAnchor);
        ui->plainTextEdit->setTextCursor(cursor);
    }
}

void UploadVideoPage::onChangeBtnClicked()
{
    QString fileName = QFileDialog::getOpenFileName(nullptr, "选择视频封面图", "", "Images (*.png *jpg)");
    if (fileName.isEmpty())
    {
        LOG() << "用户取消了封面图的选择";
        return ;
    }
    QPixmap pixmap(fileName);
    // 进行伸缩变形
    if (pixmap.isNull()) return ;
    pixmap = pixmap.scaled(ui->imageLabel->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    ui->imageLabel->setPixmap(pixmap);

    // 将用户选择的图片作为封面，同时将其上传到服务器
    uploadPhoto(fileName);
}

void UploadVideoPage::onUpdataTags(const QString &kinds)
{
    LOG() << "更新分类： " << kinds;
    addTagsByKind(kinds);
}

void UploadVideoPage::onUploadVideoDone(const QString &videoId)
{
    ui->uploadProcess->setText("上传完成");
    ui->downIcon->show();
    this->videoFileId = videoId;
    isUploadVideoOk = true;

    // 设置视频的首帧
    QString firstFrame = MpvPlayer::getVideoFirstFrame(videoPath);
    if (firstFrame.isEmpty()){
        // 上传失败
        LOG() << "获取首帧失败";
        return ;
    }

    QPixmap pixmap(firstFrame);
    pixmap = pixmap.scaled(ui->imageLabel->size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
    ui->imageLabel->setPixmap(pixmap);
    uploadPhoto(firstFrame);
    QFile::remove(firstFrame);

    // 获取视频的总时长
    // 现在不需要视频渲染出来
    mpvPlayer = new MpvPlayer();
    connect(mpvPlayer, &MpvPlayer::durationChanged, this, &UploadVideoPage::getDurationDone, Qt::UniqueConnection);
    mpvPlayer->startPlay(videoPath);
    mpvPlayer->pause();

}

void UploadVideoPage::getDurationDone(int64_t duration)
{
    LOG() << "duration: " << duration;
    this->duration = duration;
    isDurationOk = true;
    disconnect(mpvPlayer, &MpvPlayer::durationChanged, nullptr, nullptr);
    delete mpvPlayer;
    mpvPlayer = nullptr;
}
void UploadVideoPage::uploadPhoto(const QString &photoPath)
{
    // 读取图片的数据，并将数据发送给服务器
    auto imageData = loadFileToByteArray(photoPath);
    if (imageData.isEmpty()){
        LOG() << "读取文件失败";
        return ;
    }
    auto datacenter = model::DataCenter::getInstance();
    datacenter->uploadPhotoAsync(imageData, ui->imageLabel);
}

void UploadVideoPage::resetPage()
{
    ui->fileName->setText("【这里是文件名】直接取源文件名称即可");
    ui->uploadProcess->setText("上传中...");

    ui->vidoeTitle->setText("");
    ui->plainTextEdit->setPlainText("");
    ui->imageLabel->setStyleSheet("#imageLabel{"
                                  "border-image:url(:/images/uploadVideoPage/fengmian.png);"
                                  "}");
    // 分类和标签恢复到默认值
    ui->kinds->setCurrentIndex((-1));
    addTagsByKind("");

    isUploadPhotoOk = false;
    isUploadVideoOk = false;
    isDurationOk = false;

    videoPath = "";
    videoFileId = "";
    coverImageId = "";
    duration = 0;
}

void UploadVideoPage::addTagsByKind(const QString &kind)
{
    // 1. 清除以前的数据
    // 获取layout中的元素将其清除掉
    auto tagBtnList = ui->tagWidget->findChildren<QPushButton*>();
    for (auto& tagBtn : tagBtnList)
    {
        ui->tagLayout->removeWidget(tagBtn);
        delete tagBtn;
    }
    // 获取到水平的空白间距，也要删除掉
    auto spaceItem = ui->tagLayout->itemAt(ui->tagLayout->count() - 1);
    ui->tagLayout->removeItem(spaceItem);
    // 2. 获取当前分类中的标签
    if (kind.isEmpty())
    {
        return ;
    }
    auto datacenter = model::DataCenter::getInstance();
    auto kindAndTags = datacenter->getKindAndTagClassPtr();
    auto tags = kindAndTags->getTagsByKind(kind).keys();
    // 3. 添加标签到layout中
    for (auto& tag : tags)
    {
        auto tagBtn = new QPushButton(ui->tagWidget);
        tagBtn->setFixedSize(98, 49);
        tagBtn->setText(tag);
        tagBtn->setCheckable(true); // 现在设置按钮的状态就有两种，选中和未选中
        // qpushbutton::checked 当前状态为未选中
        // qpushbutton::unchecked 当前按钮未选中
        tagBtn->setStyleSheet("QPushButton{"
                              "border:1px solid #3ecefe;"
                              "border-radius:4px;"
                              "color:#3ecefe;"
                              "font-size:16px;"
                              "font-family:微软雅黑;"
                              "background-color:#ffffff;"
                              "}"
                              "QPushButton:checked{"
                              "background-color:#3ecefe;"
                              "color:#ffffff;"
                              "}"
                              "QPushButton:unchecked"
                              "{background-color:#ffffff;"
                              "color:#3ecefe;}");

        ui->tagLayout->addWidget(tagBtn);
    }
    // 在tagLayout的最后，添加一个弹簧，将所有的按钮挤到左侧去
    ui->tagLayout->insertSpacing(tags.size(), ui->tagWidget->width() - (98 + 20) * tags.size());
    ui->tagLayout->setSpacing(20);
}


