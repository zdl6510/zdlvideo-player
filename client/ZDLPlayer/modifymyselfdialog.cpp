#include "modifymyselfdialog.h"
#include "ui_modifymyselfdialog.h"
#include "util.h"
ModifyMyselfDialog::ModifyMyselfDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ModifyMyselfDialog)
{
    ui->setupUi(this);
    setWindowFlag(Qt::FramelessWindowHint);
    ui->passwdWidget->hide();

    // 绑定按钮中的槽函数
    connect(ui->submitBtn, &QPushButton::clicked, this, &ModifyMyselfDialog::onSubmitBtnclicked);
    connect(ui->cancleBtn, &QPushButton::clicked, this, &ModifyMyselfDialog::onCancleBtnClicked);
    connect(ui->passwdBtn, &QPushButton::clicked, this, &ModifyMyselfDialog::showPasswdDlg);
    connect(ui->changePasswdBtn, &QPushButton::clicked, this, &ModifyMyselfDialog::showPasswdDlg);
}

ModifyMyselfDialog::~ModifyMyselfDialog()
{
    delete ui;
}

void ModifyMyselfDialog::onSubmitBtnclicked()
{
    LOG() << "提交";
}

void ModifyMyselfDialog::onCancleBtnClicked()
{
    close();
}


void ModifyMyselfDialog::showPasswdDlg()
{
    auto dlg = new NewPasswdDialog();
    dlg->exec();

    auto passwd = dlg->getPasswd();
    if (passwd.isEmpty())
    {
        LOG() << "用户取消设置";
        return ;
    }
    LOG() << "新密码已经设置" << passwd;
    // 隐藏修改密码的按钮，，显示已经修改
    ui->passwdBtn->hide();
    ui->passwdWidget->show();
    delete dlg;
}
