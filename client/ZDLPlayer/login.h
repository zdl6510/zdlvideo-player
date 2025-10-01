#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>
#include <QDialog>
#include <QMouseEvent>
#include "util.h"
namespace Ui {
class Login;
}

class Login : public QDialog
{
    Q_OBJECT

public:
    explicit Login(QWidget *parent = nullptr);
    ~Login();
    void reset();
private:
    Ui::Login *ui;
    QPoint dragPos;
    QString authcodeId;

    void initSlots();
    void setRegularInput();

    virtual void mousePressEvent(QMouseEvent* event);
    virtual void mouseMoveEvent(QMouseEvent* event);
private slots:
    void onPasswdBtnClicked();
    void onMessageBtnClicked();
    void setDropShadow();
    void onAuthcodeBtnClicked();
    // 登录注册按钮点击之后
    void onLoginAndRegisterBtnClicked();
    // 立即注册按钮
    void onRegisterBtnClicked();
    // 获取短信验证成功
    void onAuthcodeDone(const QString& authcodeId);
    // 密码登录
    void onLoginNowBtnClicked();

signals:
    void loginSuccess();
    void loginFailed();
};

#endif // LOGIN_H
