#include "searchlineedit.h"

SearchLineEdit::SearchLineEdit(QWidget *parent)
    : QLineEdit{parent}
{
    // 设置一下编辑框的大小
    setFixedSize(320, 36);
    // 设置placeHolder
    setPlaceholderText("请输入你感兴趣的内容");
    setTextMargins(33, 0, 0, 0);
    setObjectName("search");
    setStyleSheet("#search{background-color:#ffffff;"
                  "border-radius: 18px;"
                  "border:1px solid #3ecefe;"
                  "font-size:14px;"
                  "font-style:normal}");
    // 有一个搜索的图片
    auto searchImage = new QLabel(this);
    searchImage->setFixedSize(16, 16);
    searchImage->setPixmap(QPixmap(":/images/homePage/sousuo.png"));

    // 搜索按钮
    auto searchBtn = new QPushButton(this);
    searchBtn->setText("搜索");
    searchBtn->setFixedSize(62, 32);
    searchBtn->setStyleSheet("background-color:#3ecefe;"
                             "border-radius:16px;"
                             "font-family:微软雅黑;"
                             "font-size:14px;"
                             "color:#ffffff;"
                             "font-style:normal");

    //将图片和按钮放到水平布局器中
    auto layout = new QHBoxLayout(this);
    layout->addWidget(searchImage);
    layout->addStretch();
    layout->addWidget(searchBtn);
    // 按照这样的方式设置整个布局器
    // int left, int top, int right, int bottom
    layout->setContentsMargins(11, 0, 2, 0);
    // 设置搜索框的槽函数
    connect(searchBtn, &QPushButton::clicked, this, &SearchLineEdit::onSearckBtnClicked);
    connect(this, &QLineEdit::returnPressed, this, &SearchLineEdit::onSearckBtnClicked);
}

void SearchLineEdit::onSearckBtnClicked()
{

    // 打印成功就是完成了这一不得操作，这个 QsearchLineEdit的编辑就完成了！！！
    emit searchVideo(this->text());
}
