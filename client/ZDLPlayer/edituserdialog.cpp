#include "edituserdialog.h"
#include "ui_edituserdialog.h"
#include "util.h"
#include "zdlplayer.h"
EditUserDialog::EditUserDialog(QWidget *parent, const QString& text, model::AdminInfo& adminInfo)
    : QDialog(parent)
    , ui(new Ui::EditUserDialog)
    ,adminInfo(adminInfo)
{
    ui->setupUi(this);
    setWindowFlag(Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);

    ui->titleLabel->setText(text);
    // 移动窗口的位置，让其与zdlplayer的左上角对其

    auto zdlplayer = ZDLPlayer::getInstance();
    ui->content->move(ui->bg->mapToGlobal(QPoint((zdlplayer->width() - ui->content->width()) / 2,
                                                 (zdlplayer->height() - ui->content->height()) / 2)));
    this->move(zdlplayer->mapToGlobal(QPoint(0, 0)));

    // 对邮箱进行限制
    QRegularExpression regexp(R"([a-zA-Z0-9._%*-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    QValidator* validator = new QRegularExpressionValidator(regexp, this);
    ui->emailEdit->setValidator(validator);

    // 设置管理用户
    ui->roleComboBox->addItem("平台管理员");
    ui->roleComboBox->setCurrentIndex(0);

    // 设置管理员的信息
    ui->nameEdit->setText(adminInfo.nickname);
    ui->emailEdit->setText(adminInfo.email);
    if (adminInfo.userId.isEmpty()){
        // 编辑管理员信息
        // 目前角色也只有一个
        if (model::RoleType::Admin == adminInfo.roleType){
            ui->roleComboBox->setCurrentIndex(0);
        }

        if (model::enable == adminInfo.userStatus){
            ui->startBtn->setChecked(true);
        }else{
            ui->stopBtn->setChecked(true);
        }
        ui->commentTextEdit->setPlainText(adminInfo.userMemo);
    }
    // 编辑框内容改变
    connect(ui->commentTextEdit, &QPlainTextEdit::textChanged, this, [this](){
        auto str = ui->commentTextEdit->toPlainText();
        int wordCount = str.length();
        if (wordCount > 10)
        {
            wordCount = 10;
            ui->commentTextEdit->setPlainText(str.mid(0, 10));
        }
        ui->wordCount->setText(QString::number(wordCount) + "/10");

        auto textCursor = ui->commentTextEdit->textCursor();
        textCursor.movePosition(QTextCursor::End, QTextCursor::MoveAnchor);
        ui->commentTextEdit->setTextCursor(textCursor);
    });
    connect(ui->submitBtn, &QPushButton::clicked, this, &EditUserDialog::onSubmitBtnClicked);
    connect(ui->cancelBtn, &QPushButton::clicked, this, &EditUserDialog::onCancelBtnClicked);
}

EditUserDialog::~EditUserDialog()
{
    delete ui;
}

bool EditUserDialog::getCommitResult() const
{
    return isCommit;
}

void EditUserDialog::onSubmitBtnClicked()
{
    //验证邮箱的格式是否正确
    if (!ui->emailEdit->hasAcceptableInput()){
        Toast::showMessage("管理员邮箱格式错误！");
        return ;
    }
    // 当用户点击提交时，将新增或编辑的管理员信息收集 adminInfo
    adminInfo.email = ui->emailEdit->text();

    // 角色
    adminInfo.roleType = model::RoleType::Admin;

    // 昵称
    adminInfo.nickname = ui->nameEdit->text();
    //状态
    model::AdminStatus adminStatus = model::AdminStatus::enable;
    if (ui->stopBtn->isChecked()) adminStatus = model::AdminStatus::disable;
    // 注意禁止管理员自己修改自己
    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    if (myselfInfo->userId == adminInfo.userId && adminStatus != adminInfo.userStatus){
        Toast::showMessage("禁止管理员自己修改自己!");
        return ;
    }

    adminInfo.userStatus = adminStatus;
    adminInfo.userMemo = ui->commentTextEdit->toPlainText();
    isCommit = true;
    close();
}

void EditUserDialog::onCancelBtnClicked()
{
    isCommit = false;
    close();
}

void EditUserDialog::setEmailEditReadOnly(bool isReadOnly)
{
    ui->emailEdit->setReadOnly(isReadOnly);
}
