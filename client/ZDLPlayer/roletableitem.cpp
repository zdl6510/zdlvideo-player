#include "roletableitem.h"
#include "ui_roletableitem.h"
#include "edituserdialog.h"
RoleTableItem::RoleTableItem(QWidget *parent, const model::AdminInfo& adminInfo, int squenNum) :
    QWidget(parent),
    ui(new Ui::RoleTableItem),
    adminInfo(adminInfo)
{
    ui->setupUi(this);
    initStyleSheet();
    updateUI(squenNum);

    connect(ui->editBtn, &QPushButton::clicked, this, &RoleTableItem::onEditBtnClicked);

    auto datacenter = model::DataCenter::getInstance();
    connect(datacenter, &model::DataCenter::editAdminDone, this, [&](){
        ui->phoneLabel->setText(this->adminInfo.nickname);
        ui->nameLabel->setText(this->adminInfo.nickname);
        // 状态
        if (model::enable == adminInfo.userStatus){
            // 启用
            ui->statusBtn->setText("禁用");
        }else if (model::disable == adminInfo.userStatus){
            // 禁用状态
            ui->statusBtn->setText("启用");
        }
        // 修改状态按钮样式
        ui->statusBtn->setStyleSheet(styleSheet[ui->statusBtn->text()]);
        // 备注
        ui->commentLabel->setText(adminInfo.userMemo);
    });
}

RoleTableItem::~RoleTableItem()
{
    delete ui;
}

void RoleTableItem::updateUI(int squenNum)
{
    // 序号
    ui->idLabel->setText(QString::number(squenNum));
    // 用户角色
    if (this->adminInfo.roleType == model::Admin){
        // 普通管理员
        ui->roleLabel->setText("平台管理员");

    }else if (model::SupperAdmin == adminInfo.roleType){
        // 超级管理员: 没有编辑和删除的操作，只显示一个按钮，状态按钮的点击操作禁用
        ui->delBtn->hide();
        ui->editBtn->setText("--");
        ui->editBtn->move(1145, 25);
        ui->editBtn->setEnabled(false);
        ui->statusBtn->setEnabled(false);
        ui->editBtn->setStyleSheet(styleSheet[ui->editBtn->text()]);
    }
    // 手机号
    ui->phoneLabel->setText(adminInfo.phoneNumber);
    // 用户昵称
    ui->nameLabel->setText(adminInfo.nickname);
    // 状态
    if (model::enable == adminInfo.userStatus){
        // 启用
        ui->statusBtn->setText("禁用");
    }else if (model::disable == adminInfo.userStatus){
        // 禁用状态
        ui->statusBtn->setText("启用");
    }
    // 修改状态按钮样式
    ui->statusBtn->setStyleSheet(styleSheet[ui->statusBtn->text()]);
    // 备注
    ui->commentLabel->setText(adminInfo.userMemo);
}

void RoleTableItem::initStyleSheet()
{
    styleSheet["启用"] = "#statusBtn{"
                         "border:none;"
                         "background-color:#ebf3ff;"
                         "border-radius:10px;"
                         "border:1px solid #ebedf0;"
                         "font-size:12px;"
                         "color:#3686ff;"
                         "}";
    styleSheet["禁用"] = "#statusBtn{"
                         "border:none;"
                         "background-color:#fff0f0;"
                         "border-radius:10px;"
                         "border:1px solid #ebedf0;"
                         "font-size:12px;"
                         "color:#fd6a6a;"
                         "}";
    styleSheet["--"] = "#editBtn{"
                       "border:none;"
                       "background-color:#ffffff;"
                       "border-radius:10px;"
                       "font-size:12px;"
                       "color:#222222;"
                       "}";
}


void RoleTableItem::onEditBtnClicked()
{
    //从 roleTaleItem中提取信息
    auto editUserDlg = new EditUserDialog(nullptr, "编辑后台用户", adminInfo);
    editUserDlg->setPhoneEditReadOnly(true);
    editUserDlg->exec();
    // 检测如果用户点击了提交按钮，向服务器发送编辑用户请求
    if (editUserDlg->getCommitResult()){
        auto datacenter = model::DataCenter::getInstance();
        datacenter->editAdminAsync(adminInfo);
    }
    delete editUserDlg;
}
