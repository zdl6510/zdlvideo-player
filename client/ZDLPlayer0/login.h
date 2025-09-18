#ifndef LOGIN_H
#define LOGIN_H

#include <QWidget>
#include <QDialog>
#include <QMouseEvent>
namespace Ui {
class Login;
}

class Login : public QDialog
{
    Q_OBJECT

public:
    explicit Login(QWidget *parent = nullptr);
    ~Login();

private:
    Ui::Login *ui;
    QPoint dragPos;

    void initSlots();
    void setRegularInput();

    virtual void mousePressEvent(QMouseEvent* event);
    virtual void mouseMoveEvent(QMouseEvent* event);
private slots:
    void onPasswdBtnClicked();
    void onMessageBtnClicked();
    void setDropShadow();
};

#endif // LOGIN_H
