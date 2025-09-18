#ifndef PAGEBUTTON_H
#define PAGEBUTTON_H

#include <QWidget>
#include <QPushButton>

class PageButton : public QPushButton
{
    Q_OBJECT
public:
    explicit PageButton(int pageNo = 1, QWidget *parent = nullptr);
    void setActive(bool isactive);
    bool getActive() const;
    void setFolded(bool folded);
    bool getFolded() const;
    void setPage(int pageNo);
    int getPage() const;
signals:

private:
    int pageno; // 按钮上的页号
    bool isActiveBtn = false;// 按钮是否被点击， 默认没有被点击
    bool isFoldBtn = false; // 按钮时候被折叠， 如果是折叠按钮，默认就不会显示页号；

};

#endif // PAGEBUTTON_H
