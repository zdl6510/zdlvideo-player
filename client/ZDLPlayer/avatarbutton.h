#ifndef AVATARBUTTON_H
#define AVATARBUTTON_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
class AvatarButton : public QPushButton
{
    Q_OBJECT
public:
    explicit AvatarButton(QWidget *parent = nullptr);
    void changeMode(bool isShow);

private:
    virtual void enterEvent(QEnterEvent* event); // 鼠标进入的时事件
    virtual void leaveEvent(QEvent* event); // 鼠标离开的事件
private:
    QLabel* mask;// 遮罩层
    bool isShow;// 是否显示
signals:
};

#endif // AVATARBUTTON_H
