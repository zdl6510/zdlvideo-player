#ifndef PAGINATOR_H
#define PAGINATOR_H

#include <QWidget>
#include <QPushButton>
#include "QLineEdit"
#include "pagebutton.h"
class Paginator : public QWidget
{
    Q_OBJECT
public:
    explicit Paginator(int pageCount = 7, QWidget *parent = nullptr);

private:
    int pageCount = 7; // 默认分页器中包含的总页数
    int pageSize = 20; // 一页显示的数据条数
    int currentPage = 1; // 当前显示的页号

    // 上页和下页
    QPushButton* prevPageBtn;
    QPushButton* nextPageBtn;

    // 页面切换按钮
    QList<PageButton*> pageBtns;
    // 跳转指定页面编辑框
    QLineEdit* pageEdit;
private:
    void setBtnStyle(QPushButton* btn);
    void initSignalAndSlots();
    void jumpToPage(int page);
    void jumpToCase1(int);
    void jumpToCase2(int);
    void jumpToCase3(int);
private slots:
    void prevPage();
    void nextPage();
    void pageBtnClicked();
signals:
    void pageChanged(int page);
};

#endif // PAGINATOR_H
