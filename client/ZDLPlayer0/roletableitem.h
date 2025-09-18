#ifndef ROLETABLEITEM_H
#define ROLETABLEITEM_H

#include <QWidget>

namespace Ui {
class RoleTableItem;
}

class RoleTableItem : public QWidget
{
    Q_OBJECT

public:
    explicit RoleTableItem(QWidget *parent = nullptr, int squenNum = 1);
    ~RoleTableItem();

private:
    Ui::RoleTableItem *ui;

private:
    void updateUI(int);

private slots:
    void onEditBtnClicked();
};

#endif // ROLETABLEITEM_H
