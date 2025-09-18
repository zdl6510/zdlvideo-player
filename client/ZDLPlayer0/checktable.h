#ifndef CHECKTABLE_H
#define CHECKTABLE_H

#include <QWidget>
#include "paginator.h"
namespace Ui {
class checkTable;
}

class checkTable : public QWidget
{
    Q_OBJECT

public:
    explicit checkTable(QWidget *parent = nullptr);
    ~checkTable();
private slots:
    void onResetBtnClicked();
    void onQueryBtnClicked();
private:
    Ui::checkTable *ui;
    Paginator* paginator;

private:
    void updateCheckTable();
};

#endif // CHECKTABLE_H
