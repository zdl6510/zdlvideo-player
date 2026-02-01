#ifndef BARRAGEEDIT_H
#define BARRAGEEDIT_H
#include <QLineEdit>
#include <QWidget>
#include <QPushButton>
#include "login.h"
class barrageEdit : public QLineEdit
{
    Q_OBJECT
public:
    explicit barrageEdit(QWidget *parent = nullptr);

    // 鼠标在编辑框中点击时
    virtual void mousePressEvent(QMouseEvent* event)override;
private:
    QPushButton* sendBtn;
    Login* login;
private slots:
    void onSendBtnClicked();

signals:
    void sendBulletScreen(const QString& text);
signals:
};

#endif // BARRAGEEDIT_H
