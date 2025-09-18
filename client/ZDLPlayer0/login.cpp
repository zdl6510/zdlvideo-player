#include "login.h"
#include "ui_login.h"
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QGraphicsDropShadowEffect>
Login::Login(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);

    // 去除窗口的边框，并设置窗口为模态对话框
    setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    setAttribute(Qt::WA_ShowModal, true);

    // 默认显示短信登陆
    ui->messageWidget->show();
    ui->passwdWidget->hide();
    // 槽函数绑定
    initSlots();
    // 限制性输入设置
    setRegularInput();
    // 设置窗口阴影效果
    setDropShadow();

}

void Login::mousePressEvent(QMouseEvent *event)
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

void Login::mouseMoveEvent(QMouseEvent *event)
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


Login::~Login()
{
    delete ui;
}
void Login::setDropShadow()
{
    // 给窗口添加阴影效果
    //! 注意：边框阴影生效还有两个前提，宿主窗口必须没有边框，宿主窗口必须透明
    auto dropShadow = new QGraphicsDropShadowEffect(this);
    dropShadow->setColor(Qt::black);
    dropShadow->setBlurRadius(3);
    dropShadow->setOffset(0, 0);
    // 现在我们知道了，直接使用这样的方式添阴影会导致控制台打印错误信息
    // this->setGraphicsEffect(dropShadow);

    ui->LoginBg->setGraphicsEffect(dropShadow);
}
void Login::initSlots()
{
    connect(ui->minBtn, &QPushButton::clicked, this, &QWidget::showMinimized);
    connect(ui->quitBtn, &QPushButton::clicked, this, &QWidget::close);
    connect(ui->messageBtn, &QPushButton::clicked, this, &Login::onMessageBtnClicked);
    connect(ui->passwdBtn, &QPushButton::clicked, this, &Login::onPasswdBtnClicked);
}

void Login::setRegularInput()
{
    // 手机号的编辑框限制
    QRegularExpression regExp("^1\\d{10}$");
    auto validator = new QRegularExpressionValidator(regExp, this);
    ui->phoneNum->setValidator(validator);

    // 验证码设置限制
    auto intValidator = new QIntValidator(0, 999999, ui->authCode);
    ui->authCode->setValidator(intValidator);
    ui->authCode->setMaxLength(6);

    ui->passwdNum->setEchoMode(QLineEdit::Password);
}

void Login::onPasswdBtnClicked()
{
    ui->messageWidget->hide();
    ui->passwdWidget->show();

    ui->passwdBtn->setStyleSheet("QPushButton{"
                                 "color:#3ecefe;"
                                 "font-weight:bold;"
                                 "border:none;"
                                 "border-bottom:6px solid #3ecefe;"
                                 "font-size:22px;}");

    ui->messageBtn->setStyleSheet("QPushButton{"
                                 "color:#222222;"
                                 "border:none;"
                                 "border-bottom:2px solid #b5ecff;"
                                  "font-size:22px;}");
}

void Login::onMessageBtnClicked()
{
    ui->messageWidget->show();
    ui->passwdWidget->hide();
    ui->messageBtn->setStyleSheet("QPushButton{"
                                 "color:#3ecefe;"
                                 "font-weight:bold;"
                                 "border:none;"
                                 "border-bottom:6px solid #3ecefe;"
                                  "font-size:22px;}");

    ui->passwdBtn->setStyleSheet("QPushButton{"
                                  "color:#222222;"
                                  "border:none;"
                                  "border-bottom:2px solid #b5ecff;"
                                 "font-size:22px;}");
}
