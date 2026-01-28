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
    ui->userStatus->addItem("禁用");
    ui->userStatus->setCurrentIndex(0);
    ui->emailLabel->setText("用户邮箱");

    // 限制编辑框只能输入的格式是邮箱
    //! 正则表达式
    QRegularExpression regExp(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    auto validator = new QRegularExpressionValidator(regExp, this);
    ui->email->setValidator(validator);

    initStyle();
    updateRoleTable();

    // 办法顶按钮的槽函数
    connect(ui->resetBtn, &QPushButton::clicked, this, &RoleTable::onRsetBtnClicked);
    connect(ui->queryBtn, &QPushButton::clicked, this, &RoleTable::onQueryBtnClicked);
    connect(ui->insertBtn, &QPushButton::clicked, this, &RoleTable::onInsertBtnClicked);
    // 获取管理员信息 -- by  phone
    auto datacenter = model::DataCenter::getInstance();
    connect(datacenter, &model::DataCenter::getAdminInfoByEmailDone, this, [&](){
        updateRoleTable();
    });
    // by status
    connect(datacenter, &model::DataCenter::getAdminInfoByStatusDone, this, [&](){
        updateRoleTable();
    });
    // 新增管理员
    connect(datacenter, &model::DataCenter::newAdminDone, this, [&](){
        getAdminList(1);
    });
    // 设置管理员状态成功
    // connect(datacenter, &model::DataCenter::setAdminStatusDone, this, [&](){
    //     getAdminList(page);
    // });
    connect(datacenter, &model::DataCenter::delAdminDone, this, [&](){
        getAdminList(1) ;
    });
    // 设置分页器
    paginator = new Paginator(0, ui->paginatorArea);
    paginator->move(0, 15);
    paginator->show();
    ui->layout->setAlignment(Qt::AlignTop);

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
    ui->email->setText("");
    ui->userStatus->setCurrentIndex(0);

    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    if (myselfInfo->isAdminDisable()){
        Toast::showMessage("您已被禁止，无法进行操作!");
    }else{
        getAdminList(1);
    }
}

void RoleTable::onQueryBtnClicked()
{
    // 设置按钮的样式高亮、查询按钮背景白色
    ui->resetBtn->setStyleSheet(styleSheet["未选中"]);
    ui->queryBtn->setStyleSheet(styleSheet["选中"]);


    // 获取管理员列表
    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    if (myselfInfo->isAdminDisable()){
        Toast::showMessage("您已被禁止，无法进行操作!");
    }else{
        adminStatus = static_cast<model::AdminStatus>(ui->userStatus->currentIndex());
        getAdminList(1);
    }
}

void RoleTable::onInsertBtnClicked()
{
    model::AdminInfo adminInfo;
    auto editUserDialog = new EditUserDialog(nullptr, "新增后台用户", adminInfo);
    editUserDialog->setEmailEditReadOnly(false);
    editUserDialog->exec();
    if (editUserDialog->getCommitResult()){
        // 如果用户点击了提交, 向服务器发送新增管理员请求
        auto datacenter = model::DataCenter::getInstance();
        datacenter->newAdminAsync(adminInfo);
    }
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
    // 1. 情况界面中的旧数据
    QLayoutItem* item = nullptr;
    while (nullptr != (item = ui->layout->takeAt(0))){
        delete item->widget();
        delete item;
    }
    // 2. 获取管理员列表
    auto datacenter = model::DataCenter::getInstance();
    auto adminListptr = datacenter->getAdminList();
    if (adminListptr == nullptr){
        return;
    }
    // 3. 重置分页器
    auto adminMap = adminListptr->adminInfos;
    int adminCountPage = model::AdminList::PAGE_COUNT;
    int totalCount = adminListptr->totalCount;
    if (page == 1){
        resetPaginator((totalCount + adminCountPage - 1) / adminCountPage);
    }

    // 4. 将管理员信息添加到界面中
    int seqNum = (page - 1) * adminCountPage + 1;
    // for (auto& imap : adminMap){
    //     auto roleTableItem = new RoleTableItem(this, imap.second, seqNum++);
    //     ui->layout->addWidget(roleTableItem);
    // }
    for (auto it = adminMap.begin(); it != adminMap.end(); it++){
        auto roleTableItem = new RoleTableItem(this, it.value(), seqNum++);
        ui->layout->addWidget(roleTableItem);
    }
}

void RoleTable::getAdminList(int page)
{
    this->page = page;
    auto datacenter = model::DataCenter::getInstance();
    auto adminList = datacenter->getAdminList();
    // adminList->adminInfos.clear();
    // 如果邮箱不为空优先按照邮箱查找
    QString emailNumber = ui->email->text();
    if (emailNumber.isEmpty() == false){
        if (!ui->email->hasAcceptableInput()){
            Toast::showMessage("输入的邮箱有误，请重新输入!");
            return ;
        }
        datacenter->getAdminInfoByEmailAsync(emailNumber);
    }else{
        // 通过状态来筛选管理员信息
        datacenter->getAdminInfoByStatusAsync(page - 1, adminStatus);
    }
}

void RoleTable::resetPaginator(int pageCount)
{
    // if (paginator) delete paginator;

    paginator = new Paginator(pageCount, ui->paginatorArea);
    paginator->move(0, 15);
    paginator->show();
    // 分页信号
    connect(paginator, &Paginator::pageChanged, this, [&](int page){
        getAdminList(page);
    });
}
