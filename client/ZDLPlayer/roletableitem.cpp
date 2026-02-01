#include "roletableitem.h"
#include "ui_roletableitem.h"
#include "edituserdialog.h"
RoleTableItem::RoleTableItem( QWidget *parent, model::AdminInfo& adminInfo, int squenNum) :
    QWidget(parent),
    ui(new Ui::RoleTableItem),
    adminInfo(adminInfo)
{
    ui->setupUi(this);
    initStyleSheet();
    updateUI(squenNum);

    connect(ui->editBtn, &QPushButton::clicked, this, &RoleTableItem::onEditBtnClicked);
    connect(ui->statusBtn, &QPushButton::clicked, this, &RoleTableItem::onStatusBtnClicked);
    connect(ui->delBtn, &QPushButton::clicked, this, &RoleTableItem::onDelBtnClicked);
    auto datacenter = model::DataCenter::getInstance();
    connect(datacenter, &model::DataCenter::editAdminDone, this, [&,datacenter](const QString& adminId){
        ui->emailLabel->setText(this->adminInfo.email);
        ui->nameLabel->setText(this->adminInfo.nickname);
        // 状态
        if (model::enable == this->adminInfo.userStatus){
            // 启用
            ui->statusBtn->setText("启用");
        }else if (model::disable == this->adminInfo.userStatus){
            // 禁用状态
            ui->statusBtn->setText("禁用");
        }
        // 修改状态按钮样式
        ui->statusBtn->setStyleSheet(styleSheet[ui->statusBtn->text()]);
        // 备注
        ui->commentLabel->setText(this->adminInfo.userMemo);

        // 该信号触发说明该管理员的信息已经同步到了服务器，现在需要更改当前dataCenter的信息

        auto& adminLists = datacenter->getAdminList()->adminInfos;
        // auto admin = std::find_if(adminLists.begin(), adminLists.end(), [&](const model::AdminInfo& adminInfo){
        //     return adminInfo.userId == adminId;
        // });
        // if (adminLists[adminId])
        if (adminLists.contains(adminId)){
            auto* admin = &adminLists[adminId];
            admin->nickname = this->adminInfo.nickname;
            admin->userStatus = this->adminInfo.userStatus;
            admin->userMemo = this->adminInfo.userMemo;
        }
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
    ui->emailLabel->setText(adminInfo.email);
    // 用户昵称
    ui->nameLabel->setText(adminInfo.nickname);
    // 状态
    if (model::enable == adminInfo.userStatus){
        // 启用
        ui->statusBtn->setText("启用");
    }else if (model::disable == adminInfo.userStatus){
        // 禁用状态
        ui->statusBtn->setText("禁用");
    }
    // 修改状态按钮样式
    ui->statusBtn->setStyleSheet(styleSheet[ui->statusBtn->text()]);
    // 备注
    ui->commentLabel->setText(adminInfo.userMemo);

    // 设置按钮的点击属性
    ui->statusBtn->setEnabled(false);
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

bool RoleTableItem::logUserIsAdminSelf(const QString &text)
{
    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    if(myselfInfo->userId == adminInfo.userId){
        Toast::showMessage(text);
        return true;
    }

    return false;
}


void RoleTableItem::onEditBtnClicked()
{
    if (logUserIsAdminSelf("管理员不能启用或禁用自己")) return ;
    // 平台管理员不能启用或禁用超级管理员用户·
    if (model::RoleType::SupperAdmin == adminInfo.roleType){
        Toast::showMessage(" 平台管理员不能启用或禁用超级管理员用户!");
        return ;
    }
    //从 roleTaleItem中提取信息
    auto editUserDlg = new EditUserDialog(nullptr, "编辑后台用户", adminInfo);
    editUserDlg->setEmailEditReadOnly(true);
    editUserDlg->exec();
    // 检测如果用户点击了提交按钮，向服务器发送编辑用户请求
    if (editUserDlg->getCommitResult()){
        auto datacenter = model::DataCenter::getInstance();
        datacenter->editAdminAsync(adminInfo);
    }
    delete editUserDlg;
}

void RoleTableItem::onStatusBtnClicked()
{
    // 管理员不能禁用自己也不能修改超级管理员

    QString statusBtnText = ui->statusBtn->text();
    if ("启用" == statusBtnText){
        adminInfo.userStatus = model::AdminStatus::enable;
        statusBtnText = "禁用";
    }else{
        adminInfo.userStatus = model::AdminStatus::disable;
        statusBtnText = "启用";
    }

    ui->statusBtn->setText(statusBtnText);
    ui->statusBtn->setStyleSheet(styleSheet[statusBtnText]);
    auto datacenter = model::DataCenter::getInstance();
    auto adminListPtr = datacenter->getAdminList();
    adminListPtr->setAdminStatus(adminInfo.userId, adminInfo.userStatus);

    // 修改管理员状态
    datacenter->setAdminStatusAsync(adminInfo);
}

void RoleTableItem::onDelBtnClicked()
{
    //  检测当前的要删除的用户是否为自己
    if (logUserIsAdminSelf("禁止删除自己")) return ;

    // 平台用户不能删除自己
    if (model::RoleType::SupperAdmin == adminInfo.roleType){
        Toast::showMessage("不能删除超级管理员");
        return ;
    }

    // 发送删除请求
    auto datacenter = model::DataCenter::getInstance();
    datacenter->delAdminAsync(adminInfo.userId);

}
