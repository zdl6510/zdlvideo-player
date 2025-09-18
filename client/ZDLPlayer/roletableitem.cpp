#include "roletableitem.h"
#include "ui_roletableitem.h"
#include "edituserdialog.h"
RoleTableItem::RoleTableItem(QWidget *parent, int squenNum) :
    QWidget(parent),
    ui(new Ui::RoleTableItem)
{
    ui->setupUi(this);
    updateUI(squenNum);

    connect(ui->editBtn, &QPushButton::clicked, this, &RoleTableItem::onEditBtnClicked);
}

RoleTableItem::~RoleTableItem()
{
    delete ui;
}

void RoleTableItem::updateUI(int squenNum)
{
    ui->idLabel->setText(QString::number(squenNum));
}

void RoleTableItem::onEditBtnClicked()
{
    auto editUserDlg = new EditUserDialog(nullptr, "编辑后台用户");
    editUserDlg->exec();
    delete editUserDlg;
}
