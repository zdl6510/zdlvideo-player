#ifndef ROLETABLEITEM_H
#define ROLETABLEITEM_H

#include <QWidget>
#include "model/data.h"
namespace Ui {
class RoleTableItem;
}

class RoleTableItem : public QWidget
{
    Q_OBJECT

public:
    explicit RoleTableItem(QWidget *parent = nullptr, const model::AdminInfo& admin = {}, int squenNum = 1);
    ~RoleTableItem();

private:
    Ui::RoleTableItem *ui;
    model::AdminInfo adminInfo;
    QHash<QString, QString> styleSheet;
private:
    void updateUI(int);
    void initStyleSheet();

private slots:
    void onEditBtnClicked();
};

#endif // ROLETABLEITEM_H
