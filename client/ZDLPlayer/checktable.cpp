#include "checktable.h"
#include "ui_checktable.h"
#include <QAbstractItemView>
#include "util.h"
#include "toast.h"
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
    QRegularExpression regExp("^[0-9a-zA-Z]{20}$");
    // 在添加一个验证器
    QValidator* validator = new QRegularExpressionValidator(regExp, this);
    // 将这个正则表达式的检验器添加到这个编辑框中，这样子用户输入文本的时候就可以
    // 自动会检查起输入的文本是不是符合真的符合正则表达式的规则
    ui->userIdEdit->setValidator(validator);

    // 创建分页器
    paginator = new Paginator(0, ui->paginatorArea);
    paginator->move(0, 15);
    paginator->show();
    ui->layout->setAlignment(Qt::AlignTop);
    // 绑定 reset and query 的槽函数
    connect(ui->resetBtn, &QPushButton::clicked, this, &checkTable::onResetBtnClicked);
    connect(ui->queryBtn, &QPushButton::clicked, this, &checkTable::onQueryBtnClicked);
    // 获取用户视频列表成功
    auto datacenter = model::DataCenter::getInstance();
    connect(datacenter, &model::DataCenter::getUserVideoListDone, this, &checkTable::updateCheckTable);

    // 获取状态视频列表成功
    connect(datacenter, &model::DataCenter::getStatusVideoListDone, this, [&](){
        updateCheckTable("", "checkpage");
    });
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
    // 获取视频列表
    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    if (myselfInfo->isAdminDisable()){
        Toast::showMessage("您已经被禁用了， 无法进行操作");
        return ;
    }
    else
        getVideoList(1);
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

    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    if (myselfInfo->isAdminDisable()){
        Toast::showMessage("您已经被禁用了， 无法进行操作");
        return ;
    }
    else
    getVideoList(1);
}

void checkTable::updateCheckTable(const QString& userId, const QString& whichPage)
{
    if ("checkpage" != whichPage) return ;

    // 清空界面上的旧视频数据
    QLayoutItem* item = nullptr;
    while (nullptr != (item = ui->layout->takeAt(0))){
        delete item->widget();
        delete item;
    }
    // 将datacenter中保存到的视频列表中的视频更新到界面
    auto datacenter = model::DataCenter::getInstance();
    auto statusVideoList = datacenter->getStatusVideoList();
    if (nullptr == statusVideoList){
        return ;
    }
    //如果获取的是第一页的视频，需要根据这种条件下的视频总数 以及 一页显示的视频总数，需要重新计算分页器上的总数
    int totalVideoCount = statusVideoList->getVideoTotalCount();
    int videoCountOfPage = model::VideoList::PAGE_COUNT;

    if (page == 1){
        int pageCount = 0;
        if (0 == totalVideoCount % videoCountOfPage){
            pageCount = totalVideoCount / videoCountOfPage;
        }
        else{
            pageCount = (totalVideoCount + videoCountOfPage - 1) / videoCountOfPage;
        }
        resetPaginator(pageCount);
    }
    auto videoList = statusVideoList->videoInfos;
    for (int i = 0; i < videoList.size(); i++){
        auto videoItem = new CheckTableItem(videoList[i], this);
        ui->layout->addWidget(videoItem);
    }
}

void checkTable::getVideoList(int page)
{
    this->page = page;

    // 先清空datacenter中保存的原有的旧视频，然后再保存新的page中的视频
    // 应为在视频审核界面，界面中都是只加载一个页的视频， 无需缓存其他页面的视频
    auto datacenter = model::DataCenter::getInstance();
    auto statusVideoList = datacenter->getStatusVideoList();
    statusVideoList->videoInfos.clear();
    // 如果用户的id编辑框不为空，优先按照用户的id获取视频列表
    // 如果用户的id编辑框为空，在按照视频状态来获取视频
    QString userId = ui->userIdEdit->text();
    if (!userId.isEmpty()){
        // 获取指定用户视频
        datacenter->getUserVideoListAsync(userId, page, model::VideoStatus::noStatus, "checkpage");
    }else{
        // 获取状态视频
        model::VideoStatus videoStatus = static_cast<model::VideoStatus>(ui->videoStatus->currentIndex());
        datacenter->getStatusVideoListAsync(videoStatus, page);
    }
}

void checkTable::resetPaginator(int pageCount)
{
    // 因为总页数发生变化，分页器上显示的页数也需要重新更新，所以可以先将旧的分页器删除重建
    if (paginator != nullptr) {
        delete paginator;
        paginator = nullptr;
    }

    paginator = new Paginator(pageCount, ui->paginatorArea);
    paginator->move(0, 15);
    paginator->show();
    connect(paginator, &Paginator::pageChanged, this, [=](int page){
        getVideoList(page);
    });
}
