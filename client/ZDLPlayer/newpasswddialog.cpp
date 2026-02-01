#include "newpasswddialog.h"
#include "ui_newpasswddialog.h"
#include "util.h"
NewPasswdDialog::NewPasswdDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::NewPasswdDialog)
{
    ui->setupUi(this);
    // 去除dialog的窗口边框！！！！
    setWindowFlag(Qt::FramelessWindowHint);
    // 现在开始绑定槽函数！
    connect(ui->cancleBtn, &QPushButton::clicked, this, [this](){
        this->close();
    });
    connect(ui->passwdEdit1, &QLineEdit::editingFinished, this, &NewPasswdDialog::onEdittingFinished);
    connect(ui->passwdEdit2, &QLineEdit::editingFinished, this, &NewPasswdDialog::onEdittingFinished);
    connect(ui->submitBtn, &QPushButton::clicked, this, &NewPasswdDialog::onSubmitBtnClicked);
}

NewPasswdDialog::~NewPasswdDialog()
{
    delete ui;
}

const QString& NewPasswdDialog::getPasswd()const
{
    return passwd;
}

void NewPasswdDialog::onEdittingFinished()
{
    LOG() << "密码输入结束";
    checkPassedEdit();
}

void NewPasswdDialog::onSubmitBtnClicked()
{
    if (!checkPassedEdit())
    {
        return ;
    }
    // 保存输入的信息
    passwd = ui->passwdEdit1->text();
    close();
}

bool NewPasswdDialog::checkPassedEdit()
{
    // 1.检测edit1 2是否为空？
    if (ui->passwdEdit1->text().isEmpty() ||
        ui->passwdEdit2->text().isEmpty())
    {
        ui->messageLabel->setText("密码不能为空");
        return false;
    }
    // 2. 检测密码是否符合条件
    auto message = passwdValid(ui->passwdEdit1->text());
    if (message.size())
    {
        ui->messageLabel->setText(message);
        return false;
    }
    message = passwdValid(ui->passwdEdit2->text());
    if (message.size())
    {
        ui->messageLabel->setText(message);
        return false;
    }
    // 3. 检测两个 edi中的密码是否相等
    if (ui->passwdEdit1->text() !=
        ui->passwdEdit2->text())
    {
        ui->messageLabel->setText("两次密码输入的不一致");
        return false;
    }
    ui->messageLabel->setText("");
    return true;
}
// 返回值的含义，就是校验后的信息
QString NewPasswdDialog::passwdValid(const QString &passwd)
{
    // 密码的条件,要求包含大小写字母和两种类型的字符，
    // 1. 以及长度必须为 8-16位
    if (passwd.length() < 8) return QString("密码长度小于8位");
    if (passwd.length() > 16) return QString("密码的长度大于16位");

    // 2. 检测字符密码是否满足大小写字母。数字。标点符号这样的要求;
    int U = 0, L = 0, D = 0, P = 0;
    for (auto& ch : passwd)
    {
        if (ch.isUpper())
        {
            U = 1;
        }else if (ch.isLower())
        {
            L = 1;
        }else if (ch.isDigit())
        {
            D = 1;
        }else if (ch.isPunct())
        {
            P = 1;
        }else
        {
            return QString("密码中只能包含，数字，大小写字母，和特殊符号");
        }
    }
    // 3. 检验密码是否包含两种上述的字符
    if (U + L + D + P >= 2)
    {
        return "";
    }
    return "密码的设置应当至少包含两种字符";

}
