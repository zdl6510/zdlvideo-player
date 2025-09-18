#ifndef ROLETABLE_H
#define ROLETABLE_H

#include <QWidget>
#include <roletableitem.h>
#include <paginator.h>
namespace Ui {
class RoleTable;
}

class RoleTable : public QWidget
{
    Q_OBJECT

public:
    explicit RoleTable(QWidget *parent = nullptr);
    ~RoleTable();

private:
    Ui::RoleTable *ui;
    QMap<QString, QString> styleSheet;
    Paginator* paginator;
private slots:
    void onRsetBtnClicked();
    void onQueryBtnClicked();
    void onInsertBtnClicked();
private:
    void initStyle();
    void updateRoleTable();
};

#endif // ROLETABLE_H
