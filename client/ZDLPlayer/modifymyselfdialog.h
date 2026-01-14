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
    const QString hidEmailNum(const QString& emailnum){
        if (emailnum.isEmpty() || emailnum.length() < 11){
            return emailnum;
        }
        return emailnum.left(3) + "****" + emailnum.right(4);
    }
};

#endif // MODIFYMYSELFDIALOG_H
