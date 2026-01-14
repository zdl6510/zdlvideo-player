#include "zdlplayer.h"
#include "newpasswddialog.h"
#include "ui_zdlplayer.h"
#include <QGraphicsDropShadowEffect>
#include "NewPasswdDialog.h"
#include "util.h"
ZDLPlayer* ZDLPlayer::instance = nullptr;
ZDLPlayer::ZDLPlayer(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ZDLPlayer)
{
    ui->setupUi(this);
    InitUI();
    connectSignalAndSlot();

}

ZDLPlayer::~ZDLPlayer()
{
    delete ui;
}

void ZDLPlayer::showSystemPageBtn(bool isShow)
{
    if (isShow){
        ui->sysPageBtn->show();
    }else{
        ui->sysPageBtn->hide();
    }
}

void ZDLPlayer::switchToUserInfoPage(const QString &userId)
{
    onSwitchPageUI(StackedWidgetPage::mypage);
    // 加载其他用户的信息
    ui->myPage->loadOtherUser(userId);
}

void ZDLPlayer::onSwitchPageUI(int pageId)
{
    ui->stackedWidget->setCurrentIndex(pageId);
    resetSwitchBtnInfo(pageId);
}

void ZDLPlayer::onSwitchPage(int pageId)
{
    onSwitchPageUI(pageId);

    // 如果切换的page是我的页面，那就需要去加载个人的信息
    if (pageId == StackedWidgetPage::mypage)
    {
        ui->myPage->loadMyself();
    }
}

void ZDLPlayer::InitUI()
{
 // 去除窗口的边框
    setWindowFlag(Qt::FramelessWindowHint)    ;
    setAttribute(Qt::WA_TranslucentBackground);

    //设置窗口的图标
    setWindowIcon(QIcon(":/images/homePage/logo.png"));

    // // 给窗口添加阴影效果
    // //! 注意：边框阴影生效还有两个前提，宿主窗口必须没有边框，宿主窗口必须透明
    auto dropShadow = new QGraphicsDropShadowEffect(this);
    dropShadow->setColor(Qt::black);
    dropShadow->setBlurRadius(5);
    dropShadow->setOffset(0, 0);
    // 现在我们知道了，直接使用这样的方式添阴影会导致控制台打印错误信息
    // this->setGraphicsEffect(dropShadow);

    ui->zdlPlayerBg->setGraphicsEffect(dropShadow);
    QPixmap pixmap(":/images/homePage/xinghuoshiping");
    ui->title->setPixmap(pixmap);
    // 设置页面切换按钮的文本和图片
    ui->homePageBtn->setTextColor("#000000");
    ui->homePageBtn->setImageAndText(":/images/homePage/shouyexuan.png", "首页", StackedWidgetPage::homepage);
    ui->sysPageBtn->setTextColor("#999999");
    ui->sysPageBtn->setImageAndText(":/images/homePage/admin.png", "系统", StackedWidgetPage::adminpage);
    ui->myPaegBtn->setTextColor("#999999");
    ui->myPaegBtn->setImageAndText(":/images/homePage/wode.png", "我的", StackedWidgetPage::mypage);
    // 默认显示首页
    ui->stackedWidget->setCurrentIndex(homepage);
    // 如果当前用户是管理员那么需要显示系统页面
    auto datacenter = model::DataCenter::getInstance();
    auto myselfInfo = datacenter->getMyselfInfo();
    if (myselfInfo->isBUser()){
        ui->sysPageBtn->show();
    }else{
        ui->sysPageBtn->hide();
    }
}

void ZDLPlayer::connectSignalAndSlot()
{
    // 两个按钮的信号 minBtn and quitBtn
    connect(ui->minBtn, &QPushButton::clicked, this, &QWidget::showMinimized);
    connect(ui->quitBtn, &QPushButton::clicked, this, [=](){
        // 在销毁之前还需将数据保存到文件，即要提前调用datacenter的析构函数
        auto datacenter = model::DataCenter::getInstance();
        delete datacenter;

        this->close();
    });
    connect(ui->homePageBtn, &PageSwitchButton::switchPage, this, &ZDLPlayer::onSwitchPage);
    connect(ui->myPaegBtn, &PageSwitchButton::switchPage, this, &ZDLPlayer::onSwitchPage);
    connect(ui->sysPageBtn, &PageSwitchButton::switchPage, this, &ZDLPlayer::onSwitchPage);
    connect(ui->myPage, &MyselfWidget::switchUploadVideoPage, this, [=](int page, const QString& filename){
        ui->uploadVideoPage->setVideoTitle(filename);
        onSwitchPage(page);
    });
    connect(ui->uploadVideoPage, &UploadVideoPage::switchMyselfPage, this, [=](int pageId){

        onSwitchPage(pageId);
    });
}

void ZDLPlayer::mousePressEvent(QMouseEvent *event)
{
    // qDebug() << "鼠标点击事件启动";
    // 先要拿到鼠标点击的位置，这个位置需要使用全局的坐标即电脑的屏幕坐标
    auto point = event->position().toPoint();
    // 检测这个位置是否在head中，是鼠标左键单击时
    if (ui->head->geometry().contains(point))
    {
        if (event->button() == Qt::LeftButton)
        {
            dragPos = event->globalPosition().toPoint() - geometry().topLeft();
            return ;
        }
    }
    QWidget::mousePressEvent(event);
}

void ZDLPlayer::mouseMoveEvent(QMouseEvent *event)
{
    // qDebug() << "鼠标移动事件";

    // 该表窗口的位置
    auto point = event->position().toPoint();
    if (ui->head->geometry().contains(point))
    {
        if (event->buttons() == Qt::LeftButton)
        {
            move(event->globalPosition().toPoint() - dragPos);
            return ;
        }
    }
}

void ZDLPlayer::resetSwitchBtnInfo(int pageId)
{
    // 重新设置bodyLeft上的按钮的文本和图片的颜色
    QList<PageSwitchButton*> switchBtns = findChildren<PageSwitchButton*> ();
    // for (auto switchBtn : switchBtns)
    // {
    //     if (switchBtn->getId() != pageId)
    //     {
    //         switchBtn->setTextColor("#999999");
    //     }
    //     else{
    //         switchBtn->setTextColor("#000000");
    //     }
    // }

    for (int i = 0; i < switchBtns.size(); i++)
    {
        if (switchBtns[i]->getId() != pageId)
        {
            switchBtns[i]->setTextColor("#999999");
        }
        else
        {
            switchBtns[i]->setTextColor("#000000");
        }
    }
    // 设置按钮的图片
    if (pageId == homepage)
    {
        ui->homePageBtn->setImage(":/images/homePage/shouyexuan.png");
        ui->sysPageBtn->setImage(":/images/homePage/admin.png");
        ui->myPaegBtn->setImage(":/images/homePage/wode.png");
    }else if (pageId == mypage)
    {
        ui->homePageBtn->setImage(":/images/homePage/shouye.png");
        ui->sysPageBtn->setImage(":/images/homePage/admin.png");
        ui->myPaegBtn->setImage(":/images/homePage/wodexuan.png");
    }else if (pageId == adminpage)
    {
        ui->homePageBtn->setImage(":/images/homePage/shouye.png");
        ui->sysPageBtn->setImage(":/images/homePage/adminxuan.png");
        ui->myPaegBtn->setImage(":/images/homePage/wode.png");
    }else
    {
        qDebug() << "暂不支持的操作";
    }
}
