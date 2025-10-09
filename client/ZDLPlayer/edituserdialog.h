#ifndef EDITUSERDIALOG_H
#define EDITUSERDIALOG_H

#include <QWidget>
#include <QDialog>
#include "./model/data.h"
#include "./model/datacenter.h"
#include "toast.h"
namespace Ui {
class EditUserDialog;
}

class EditUserDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EditUserDialog(QWidget *parent, const QString& text , model::AdminInfo& adminInfo);
    ~EditUserDialog();
    bool getCommitResult() const;
    void setPhoneEditReadOnly(bool isReadOnly);
private:
    Ui::EditUserDialog *ui;
    model::AdminInfo& adminInfo;
    bool isCommit = true;
private slots:
    void onSubmitBtnClicked();
    void onCancelBtnClicked();
};

#endif // EDITUSERDIALOG_H
