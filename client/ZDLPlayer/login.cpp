#include "login.h"
#include "ui_login.h"
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QGraphicsDropShadowEffect>
#include "toast.h"
#include "./model/datacenter.h"
Login::Login(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Login)
{
    ui->setupUi(this);

    // 去除窗口的边框，并设置窗口为模态对话框
    setWindowFlags(Qt::FramelessWindowHint | Qt::Dialog);
    setAttribute(Qt::WA_ShowModal, true);
    // 默认显示邮箱登陆
    ui->emailWidget->show();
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

void Login::reset()
{
    ui->accountNum->setText("");
    ui->passwdNum->setText("");
    ui->authCode->setText("");
    ui->emailNum->setText("");
}
void Login::setDropShadow()
{
    // 给窗口添加阴影效果
    //! 注意：边框阴影生效还有两个前提，宿主窗口必须没有边框，宿主窗口必须透明
    setAttribute(Qt::WA_TranslucentBackground);
    auto dropShadow = new QGraphicsDropShadowEffect(this);
    dropShadow->setColor(Qt::black);
    dropShadow->setBlurRadius(3);
    dropShadow->setOffset(0, 0);
    // 现在我们知道了，直接使用这样的方式添阴影会导致控制台打印错误信息
    // this->setGraphicsEffect(dropShadow);

    ui->LoginBg->setGraphicsEffect(dropShadow);

}

void Login::onAuthcodeBtnClicked()
{
    auto phoneNum = ui->emailNum->text();
    if (phoneNum.isEmpty()){
        Toast::showMessage("请输入手机号!");
    }else{
        // 校验邮箱的输入格式
        if (!ui->emailNum->hasAcceptableInput()){
            Toast::showMessage("没有合法的输入邮箱！");
            return ;
        }
        auto datacenter = model::DataCenter::getInstance();
        datacenter->getAuthcodeAsync(phoneNum);
    }
}

void Login::onAuthcodeDone(const QString &authcodeId)
{
    this->authcodeId = authcodeId;
    Toast::showMessage("验证码已经发送!");
}

void Login::onLoginNowBtnClicked()
{
    // 切换立即注册和立即登录按钮的样式
    ui->LoginNow->setStyleSheet("#LoginNow{"
                                  "background-color:#3ecefe;"
                                  "color:#ffffff;"
                                  "border-radius:36px;"
                                  "font-size:22px;"
                                  "}"
                                  "");
    ui->registeNow->setStyleSheet("#registeNow{"
                                "background-color:#ffffff;"
                                "color:#222222;"
                                "border-radius:36px;"
                                "border:1px solid #c2c9d9;"
                                "font-size:22px;"
                                "}");

    // 获取邮箱或用户昵称和密码
    QString accountNum = ui->accountNum->text();
    QString passwd = ui->passwdNum->text();
    // 发送密码登录请求
    auto datacenter = model::DataCenter::getInstance();
    datacenter->loginWithPasswdAsync(accountNum, passwd);
}

void Login::onLoginAndRegisterBtnClicked()
{
    // 检测手机号或者验证码是否输入
    auto phoneNum = ui->emailNum->text();
    auto authcode = ui->authCode->text();

    if (phoneNum.isEmpty() || authcode.isEmpty())
    {
        Toast::showMessage("邮箱 或 验证码 不能为空");
        return ;
    }

    // 校验邮箱的格式
    if (ui->emailNum->hasAcceptableInput() == false){
        Toast::showMessage("请输入合法的邮箱！");
        return ;
    }
    // 校验验证码的格式
    if (!ui->authCode->hasAcceptableInput()){
        Toast::showMessage("验证码格式输入错误！");
        return ;
    }
    // 发送邮箱登录请求
    auto datacenter = model::DataCenter::getInstance();
    // 异步请求使用邮箱登录
    datacenter->loginWithEmailAsync(phoneNum, authcode, authcodeId);

}

void Login::onRegisterBtnClicked()
{
    // 切换立即注册和立即登录按钮的样式
    ui->registeNow->setStyleSheet("#registeNow{"
                                  "background-color:#3ecefe;"
                                  "color:#ffffff;"
                                  "border-radius:36px;"
                                  "font-size:22px;"
                                  "}"
                                  "");
    ui->LoginNow->setStyleSheet("#LoginNow{"
                                "background-color:#ffffff;"
                                "color:#222222;"
                                "border-radius:36px;"
                                "border:1px solid #c2c9d9;"
                                "font-size:22px;"
                                "}");

    // 切换到邮箱登录界面
    onEmailBtnClicked();
}
void Login::initSlots()
{
    connect(ui->minBtn, &QPushButton::clicked, this, &QWidget::showMinimized);
    connect(ui->quitBtn, &QPushButton::clicked, this, &QWidget::close);
    connect(ui->emialBtn, &QPushButton::clicked, this, &Login::onEmailBtnClicked);
    connect(ui->passwdBtn, &QPushButton::clicked, this, &Login::onPasswdBtnClicked);
    connect(ui->authCodeBtn, &QPushButton::clicked, this, &Login::onAuthcodeBtnClicked);
    connect(ui->loginOrRegister, &QPushButton::clicked, this, &Login::onLoginAndRegisterBtnClicked);
    // 立即注册按钮点击
    connect(ui->registeNow, &QPushButton::clicked, this, &Login::onRegisterBtnClicked);
    // 立即登录按钮点击
    connect(ui->LoginNow, &QPushButton::clicked, this, &Login::onLoginNowBtnClicked);

    // 获取邮箱验证码成功的槽函数
    auto datacenter = model::DataCenter::getInstance();
    connect(datacenter, &model::DataCenter::getAuthcodeDone, this, &Login::onAuthcodeDone);

    // 邮箱登录成功
    connect(datacenter, &model::DataCenter::loginWithEmailDone, this, [=](){
        // 用户登录成功之后还需要由myselfWidget来获取对应用户的信息，来更新界面
        emit loginSuccess();
        close();
    });
    // 邮箱登录失败
    connect(datacenter, &model::DataCenter::loginWithEmailFailed, this, [=](const QString& errorInfo){
        emit loginFailed();
        Toast::showMessage(errorInfo);
    });
    // 密码登录成功
    connect(datacenter, &model::DataCenter::loginWithPasswdDone, this, [=](){
        // 用户登录成功之后还需要由myselfWidget来获取对应用户的信息，来更新界面
        emit loginSuccess();
        close();
    });
    // 密码登录失败
    connect(datacenter, &model::DataCenter::loginWithPasswdFailed, this, [=](const QString& errorInfo){
        emit loginFailed();
        Toast::showMessage(errorInfo);
    });

}

void Login::setRegularInput()
{
    // 邮箱的编辑框限制
    QRegularExpression regExp(R"([a-zA-Z0-9._%*-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    auto validator = new QRegularExpressionValidator(regExp, this);
    ui->emailNum->setValidator(validator);

    // 验证码设置限制
    // auto intValidator = new QIntValidator(0, 999999, ui->authCode);
    // ui->authCode->setValidator(intValidator);
    QRegularExpression regExp1(R"([0-9A-Za-z]{0,4})");
    // 2. 创建正则校验器，父对象设为ui->authCode（利用Qt父子机制自动释放内存）
    auto codeValidator = new QRegularExpressionValidator(regExp1, ui->authCode);
    // 3. 设置校验器到输入框
    ui->authCode->setValidator(codeValidator);
    ui->authCode->setMaxLength(6);

    ui->passwdNum->setEchoMode(QLineEdit::Password);
}

void Login::onPasswdBtnClicked()
{
    ui->emailWidget->hide();
    ui->passwdWidget->show();

    ui->passwdBtn->setStyleSheet("QPushButton{"
                                 "color:#3ecefe;"
                                 "font-weight:bold;"
                                 "border:none;"
                                 "border-bottom:6px solid #3ecefe;"
                                 "font-size:22px;}");

    ui->emialBtn->setStyleSheet("QPushButton{"
                                  "color:#222222;"
                                  "border:none;"
                                  "border-bottom:2px solid #b5ecff;"
                                  "font-size:22px;}");
}

void Login::onEmailBtnClicked()
{
    ui->emailWidget->show();
    ui->passwdWidget->hide();
    ui->emialBtn->setStyleSheet("QPushButton{"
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
