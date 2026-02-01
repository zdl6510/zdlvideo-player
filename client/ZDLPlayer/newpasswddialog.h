#ifndef NEWPASSWDDIALOG_H
#define NEWPASSWDDIALOG_H

#include <QWidget>
#include <QDialog>
namespace Ui {
class NewPasswdDialog;
}

class NewPasswdDialog : public QDialog
{
    Q_OBJECT

public:
    explicit NewPasswdDialog(QWidget *parent = nullptr);
    ~NewPasswdDialog();
    const QString& getPasswd()const;
private slots:
    // qedit失去焦点的时候，触发
    void onEdittingFinished();

    // 提交按钮的槽函数
    void onSubmitBtnClicked();
private:
    bool checkPassedEdit();
    QString passwdValid(const QString& passwd);
private:
    Ui::NewPasswdDialog *ui;
    QString passwd;
};

#endif // NEWPASSWDDIALOG_H
