#include "roletable.h"
#include "ui_roletable.h"
#include "util.h"
#include "edituserdialog.h"
RoleTable::RoleTable(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::RoleTable)
{
    ui->setupUi(this);
    ui->userStatus->addItem("全部分类");
    ui->userStatus->addItem("启用");
    ui->userStatus->addItem("停用");
    ui->userStatus->setCurrentIndex(0);

    // 限制编辑框只能输入的格式是手机号码
    //! 正则表达式
    QRegularExpression refExp("^1\\d{10}$");
    auto validator = new QRegularExpressionValidator(refExp, this);
    ui->phone->setValidator(validator);

    initStyle();
    updateRoleTable();

    // 办法顶按钮的槽函数
    connect(ui->resetBtn, &QPushButton::clicked, this, &RoleTable::onRsetBtnClicked);
    connect(ui->queryBtn, &QPushButton::clicked, this, &RoleTable::onQueryBtnClicked);
    connect(ui->insertBtn, &QPushButton::clicked, this, &RoleTable::onInsertBtnClicked);
    // 设置分页器
    paginator = new Paginator(20, ui->paginatorArea);
    paginator->move(0, 15);
    paginator->show();

}

RoleTable::~RoleTable()
{
    delete ui;
}

void RoleTable::onRsetBtnClicked()
{
    // 让重置按钮高亮显示，查询按钮非高亮；
    // 设置按钮的样式高亮、查询按钮背景白色
    ui->resetBtn->setStyleSheet(styleSheet["选中"]);
    ui->queryBtn->setStyleSheet(styleSheet["未选中"]);
    ui->phone->setText("");
    ui->userStatus->setCurrentIndex(0);
    LOG() << "重置按钮点击";
}

void RoleTable::onQueryBtnClicked()
{
    // 设置按钮的样式高亮、查询按钮背景白色
    ui->resetBtn->setStyleSheet(styleSheet["未选中"]);
    ui->queryBtn->setStyleSheet(styleSheet["选中"]);


    LOG() << "查询按钮点击";
}

void RoleTable::onInsertBtnClicked()
{
    auto editUserDialog = new EditUserDialog(nullptr, "新增后台用户");;

    editUserDialog->exec();
    delete editUserDialog;
}

void RoleTable::initStyle()
{
    styleSheet.insert("选中", "background-color: #3eceff;"
                              "border-radius: 4px;"
                              "font-family:微软雅黑;"
                              "font-size:14px;"
                              "color:#ffffff;");
    styleSheet.insert("未选中", "background-color:#ffffff;"
                                "border-radius:4px;"
                                "border:1px solid #dcdee0;"
                                "font-family:微软雅黑;"
                                "font-size:14px;"
                                "color:#222222;");
}

void RoleTable::updateRoleTable()
{
    // 现在添加 roletabelItem 进入
    for (int i = 0; i < 20; i++)
    {
        auto roleItem = new RoleTableItem(this, i + 1);
        ui->layout->addWidget(roleItem);
    }
}
