#ifndef CHECKTABLE_H
#define CHECKTABLE_H

#include <QWidget>
#include "paginator.h"
#include "model/datacenter.h"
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
    void updateCheckTable(const QString& userId, const QString& wihchPage);
private:
    Ui::checkTable *ui;
    Paginator* paginator;
    int page = 1;

private:

    void getVideoList(int page);
    void resetPaginator(int pageCount);
};

#endif // CHECKTABLE_H
