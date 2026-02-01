#ifndef ROLETABLE_H
#define ROLETABLE_H

#include <QWidget>
#include <roletableitem.h>
#include "paginator.h"
#include "./model/datacenter.h"
#include "toast.h"
#include "util.h"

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
    int page = 1;
    model::AdminStatus adminStatus;
private slots:
    void onRsetBtnClicked();
    void onQueryBtnClicked();
    void onInsertBtnClicked();
private:
    void initStyle();
    void updateRoleTable();
    // 获取管理员列表
    void getAdminList(int page);
    // 重置分页器
    void resetPaginator(int page);
};

#endif // ROLETABLE_H
