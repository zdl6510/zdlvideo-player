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
    explicit RoleTableItem(QWidget *parent, model::AdminInfo& admin, int squenNum);
    ~RoleTableItem();

private:
    Ui::RoleTableItem *ui;
    model::AdminInfo adminInfo;
    QHash<QString, QString> styleSheet;
private:
    void updateUI(int);
    void initStyleSheet();
    bool logUserIsAdminSelf(const QString& text);

private slots:
    void onEditBtnClicked();
    void onStatusBtnClicked();
    void onDelBtnClicked();
};

#endif // ROLETABLEITEM_H
