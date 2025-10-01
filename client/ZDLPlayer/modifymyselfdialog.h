#ifndef MODIFYMYSELFDIALOG_H
#define MODIFYMYSELFDIALOG_H

#include <QWidget>
#include <QDialog>
#include "newpasswddialog.h"
#include "./model/datacenter.h"
namespace Ui {
class ModifyMyselfDialog;
}

class ModifyMyselfDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ModifyMyselfDialog(QWidget *parent = nullptr);
    ~ModifyMyselfDialog();
private slots:
    void onSubmitBtnclicked();
    void onCancleBtnClicked();
    void showPasswdDlg();
private:
    Ui::ModifyMyselfDialog *ui;
    QString newPasswd;
private:
    const QString hidePhoneNum(const QString& phoneNum){
        if (phoneNum.isEmpty() || phoneNum.length() < 11){
            return phoneNum;
        }
        return phoneNum.left(3) + "****" + phoneNum.right(4);
    }
};

#endif // MODIFYMYSELFDIALOG_H
