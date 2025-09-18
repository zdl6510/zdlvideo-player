#ifndef EDITUSERDIALOG_H
#define EDITUSERDIALOG_H

#include <QWidget>
#include <QDialog>
namespace Ui {
class EditUserDialog;
}

class EditUserDialog : public QDialog
{
    Q_OBJECT

public:
    explicit EditUserDialog(QWidget *parent = nullptr, const QString& text = "新增后台用户");
    ~EditUserDialog();

private:
    Ui::EditUserDialog *ui;

private slots:
    void onSubmitBtnClicked();
    void onCancelBtnClicked();
};

#endif // EDITUSERDIALOG_H
