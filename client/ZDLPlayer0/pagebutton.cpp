#include "pagebutton.h"
#include <QSize>
PageButton::PageButton(int pageNo, QWidget *parent)
    : QPushButton{parent}
{
    this->pageno = pageNo;

    // 设置按钮的尺寸和图标的尺寸
    setFixedSize(32, 32);
    setIconSize(QSize(16, 16));

    // 设置按钮上的文本
    if (isFoldBtn)
    {
        setText("...");
    }else
    {
        setText(QString::number(pageno));
    }

    // 设置按钮的选中状态
    setActive(isActiveBtn);



}

void PageButton::setActive(bool isactive)
{
    this->isActiveBtn = isactive;
    if (isactive)
    {
        setStyleSheet("QPushButton{"
                      "color:#ffffff;"
                      "background-color:#3ecefe;"
                      "border:1px solid #3ecefe;"
                      "border-radius:2px;}");
    }else{
        setStyleSheet("QPushButton{"
                      "color:#000000;"
                      "background-color:#ffffff;"
                      "border:1px solid #d9d9d9;"
                      "border-radius:2px;}");
    }
}

bool PageButton::getActive() const
{
    return isActiveBtn;
}

void PageButton::setFolded(bool folded)
{
    this->isFoldBtn = folded;
    if (isFoldBtn)
    {
        setText("...");
    }else{
        setText(QString::number(pageno));
    }
}

bool PageButton::getFolded() const
{
    return isFoldBtn;
}

void PageButton::setPage(int pageNo)
{
    pageno = pageNo;
    setText(QString::number(pageNo));
}

int PageButton::getPage() const
{
    return pageno;
}
