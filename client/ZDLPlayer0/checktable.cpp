#include "checktable.h"
#include "ui_checktable.h"
#include <QAbstractItemView>
#include "util.h"
#include "checktableitem.h"

checkTable::checkTable(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::checkTable)
{
    ui->setupUi(this);

    ui->videoStatus->addItem("全部分类");
    ui->videoStatus->addItem("待审核");
    ui->videoStatus->addItem("审核通过");
    ui->videoStatus->addItem("审核驳回");
    ui->videoStatus->addItem("已下架");
    ui->videoStatus->addItem("转码中");

    ui->videoStatus->setCurrentIndex(0);

    // 给用户的编辑框添加限制,此处采用正则表达式的方式来实现字符排列方式的匹配
    QRegularExpression regExp("^[0-9a-f]{4}-[0-9a-f]{8}-[0-9a-f]{4}$");
    // 在添加一个验证器
    QValidator* validator = new QRegularExpressionValidator(regExp, this);
    // 将这个正则表达式的检验器添加到这个编辑框中，这样子用户输入文本的时候就可以
    // 自动会检查起输入的文本是不是符合真的符合正则表达式的规则
    ui->userIdEdit->setValidator(validator);

    updateCheckTable();

    // 绑定 reset and query 的槽函数
    connect(ui->resetBtn, &QPushButton::clicked, this, &checkTable::onResetBtnClicked);
    connect(ui->queryBtn, &QPushButton::clicked, this, &checkTable::onQueryBtnClicked);

    // 创建分页器
    paginator = new Paginator(10, ui->paginatorArea);
    paginator->move(0, 15);
    paginator->show();

}

checkTable::~checkTable()
{
    delete ui;
}

void checkTable::onResetBtnClicked()
{
    // 设置按钮的样式高亮、查询按钮背景白色
    ui->resetBtn->setStyleSheet("background-color: #3eceff;"
                                "border-radius: 4px;"
                                "font-family:微软雅黑;"
                                "font-size:14px;"
                                "color:#ffffff;");
    ui->queryBtn->setStyleSheet("background-color:#ffffff;"
                                "border-radius:4px;"
                                "border:1px solid #dcdee0;"
                                "font-family:微软雅黑;"
                                "font-size:14px;"
                                "color:#222222;");

    ui->userIdEdit->setText("");
    ui->videoStatus->setCurrentIndex(0);
    LOG() << "重置按钮点击";

}

void checkTable::onQueryBtnClicked()
{
    // 设置按钮的样式高亮、查询按钮背景白色
    ui->queryBtn->setStyleSheet("background-color: #3eceff;"
                                "border-radius: 4px;"
                                "font-family:微软雅黑;"
                                "font-size:14px;"
                                "color:#ffffff;");
    ui->resetBtn->setStyleSheet("background-color:#ffffff;"
                                "border-radius:4px;"
                                "border:1px solid #dcdee0;"
                                "font-family:微软雅黑;"
                                "font-size:14px;"
                                "color:#222222;");

    ui->userIdEdit->setText("");
    ui->videoStatus->setCurrentIndex(0);
    LOG() << "查询按钮点击";
}

void checkTable::updateCheckTable()
{
    // 将checkTableItem添加到layout中
    for (int i = 0; i < 20; i++)
    {
        auto videoItem = new CheckTableItem();
        ui->layout->addWidget(videoItem);
    }
}
