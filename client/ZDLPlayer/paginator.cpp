#include "paginator.h"
#include "util.h"
#include <QLabel>
#include<QHBoxLayout>
Paginator::Paginator(int pageCount, QWidget *parent)
    : QWidget{parent}
{
    this->pageCount = pageCount;
    // 设置页面的尺寸
    setMinimumSize(1270, 32);

    // 创建水平布局器
    QHBoxLayout* layout = new QHBoxLayout();
    this->setLayout(layout);
    layout->setContentsMargins(0, 0, 3, 0);
    layout->setSpacing(8);

    // 创建上一页的按钮
    prevPageBtn = new QPushButton();
    prevPageBtn->setIcon(QIcon(":/images/admin/arrow-left.png"));
    setBtnStyle(prevPageBtn);
    // 注意还需要设置样式

    // 创建下一页的按钮
    nextPageBtn = new QPushButton();
    nextPageBtn->setIcon(QIcon(":/images/admin/arrow-right.png"));
    setBtnStyle(nextPageBtn);
    // 接下来向页面中添加按钮
    if (pageCount <= 7)
    {
        //此时不需要折叠按钮
        for (int i = 1; i <= pageCount; ++i)
        {
            auto pagebtn = new PageButton(i);
            if (1 == i)
            {
                pagebtn->setActive(true);
            }
            pageBtns.append(pagebtn);
        }
    }
    else
    {
        // 如果超过7个页面，前5个按钮上的我呢本显示页号
        // 第6个按钮设置为折叠按钮
        // 第7个按钮上的文本显示总页数 pageCount
        // 默认选中第一个按钮
        for (int i = 1; i <= 5; i++)
        {
            PageButton* pagebtn = new PageButton(i);
            if (1 == i)
            {
                pagebtn->setActive(true);
            }
            pageBtns.append(pagebtn);
        }
        // 折叠按钮
        auto foldedBtn = new PageButton(0);
        foldedBtn->setFolded(true);
        pageBtns.emplaceBack(foldedBtn);

        // 添加最后一页的按钮
        auto lastPageBtn = new PageButton(pageCount);
        pageBtns.emplaceBack(lastPageBtn);
    }
    // 创建输入也好的编辑框
    pageEdit = new QLineEdit();
    pageEdit->setFixedSize(48, 32);
    pageEdit->setAlignment(Qt::AlignCenter);
    pageEdit->setStyleSheet("QLineEdit{"
                            "background-color:#ffffff;"
                            "border:1px solid #d9d9d9;"
                            "border-radius:2px;}");

    // 跳至 ... 页的Qlabel
    auto jumpToLabel = new QLabel("跳至");
    auto pageLabel = new QLabel("页");

    // 将元素添加到分页器中
    layout->addStretch(); // 在左侧添加一个空白区域
    layout->addWidget(prevPageBtn);
    for (int i = 0; i < pageBtns.size(); i++)
    {
        layout->addWidget(pageBtns[i]);
    }
    layout->addWidget(nextPageBtn);
    layout->addWidget(jumpToLabel);
    layout->addWidget(pageEdit);
    layout->addWidget(pageLabel);

    initSignalAndSlots();
}

void Paginator::setBtnStyle(QPushButton *btn)
{
    btn->setFixedSize(32, 32);
    btn->setIconSize(QSize(32, 32));
    btn->setStyleSheet("QPushButton{"
                       "color:#000000;"
                       "background-color:#ffffff;"
                       "border:1px solid #d9d9d9;"
                       "border:-radius:2px;}");
}

void Paginator::initSignalAndSlots()
{
    // 绑定上一页和下一页的信号槽;
    connect(prevPageBtn, &QPushButton::clicked, this, &Paginator::prevPage);
    connect(nextPageBtn, &QPushButton::clicked, this, &Paginator::nextPage);

    // 绑定页面按钮信号槽
    for (auto& pageBtn : pageBtns)
    {
        connect(pageBtn,&QPushButton::clicked, this, &Paginator::pageBtnClicked);
    }

    // 绑定编辑框函数 信号槽,编辑框完成之后回到首页
    connect(pageEdit, &QLineEdit::returnPressed, this, [=](){
        int pageNo = pageEdit->text().toInt();
        if (pageNo < 1) pageNo = 1;
        else if (pageNo > pageCount) pageNo = pageCount;
        jumpToPage(pageNo);
    });
}
//!!! 最核心的模块
void Paginator::jumpToPage(int pageNo)
{

    if (pageCount <= 7)
    {
        // 总页数不超过7，直接将pageno 设置为激活按钮，此时不需要折叠
        for (auto& pageBtn : pageBtns)
        {
            pageBtn->setActive(false);
        }
        // pageBtns的下标是从0开始的，而pageno从1开始
        pageBtns[pageNo - 1]->setActive(true);
        currentPage = pageNo;
    }else
    {
        if (pageNo <= 5)
        {
            // situation one:查看前5个页，有一个折叠按钮 6
            jumpToCase1(pageNo);
        }else if(pageNo >= pageCount - 4)
        {
            // situation two:查看后5页，有一个折叠按钮2
            jumpToCase2(pageNo);
        }
        else{
            // situation three: 查看中间页--有两个折叠按钮2 6
            jumpToCase3(pageNo);
        }
    }
    emit pageChanged(pageNo);
}

void Paginator::jumpToCase1(int pageNo)
{
    // page <= 5
    // 固定7个按钮， 前5个按钮显示为 1~5 的页号
    // 6个按钮为折叠按钮，但是页号是6
    // 第7个按钮是最大也好
    // pageNo设置为激活按钮
    pageBtns[0]->setPage(1);
    pageBtns[1]->setPage(2);
    pageBtns[2]->setPage(3);
    pageBtns[3]->setPage(4);
    pageBtns[4]->setPage(5);
    pageBtns[5]->setPage(6);
    pageBtns[6]->setPage(7);

    // 处理激活状态和折叠状态
    for (int i = 0; i < pageBtns.size(); i++)
    {
        if (pageNo == pageBtns[i]->getPage()){
            pageBtns[i]->setActive(true);
        }else{
            pageBtns[i]->setActive(false);
        }
        // 将第6个按钮设置为折叠按钮，实际在数组中的位置是 5
        if (5 == i)
        {
            pageBtns[i]->setFolded(true);
        }else{
            pageBtns[i]->setFolded(false);
        }
    }
}

void Paginator::jumpToCase2(int pageNo)
{
    // page >= pageCount - 4的情况
    // 固定7个按钮， 第一个按钮显示第一页，
    // 第二个按钮显示为折叠按钮
    // 其余的按钮依次 page - 4递增
    pageBtns[0]->setPage(1);
    pageBtns[1]->setPage(pageCount - 5);
    pageBtns[2]->setPage(pageCount - 4);
    pageBtns[3]->setPage(pageCount - 3);
    pageBtns[4]->setPage(pageCount - 2);
    pageBtns[5]->setPage(pageCount - 1);
    pageBtns[6]->setPage(pageCount);

    // 处理激活状态和折叠状态
    for (int i = 0; i < pageBtns.size(); i++)
    {
        if (pageNo == pageBtns[i]->getPage()){
            pageBtns[i]->setActive(true);
        }else{
            pageBtns[i]->setActive(false);
        }

        if (1 == i)
        {
            pageBtns[i]->setFolded(true);
        }else{
            pageBtns[i]->setFolded(false);
        }
    }
}

void Paginator::jumpToCase3(int pageNo)
{
    // 第一个按钮 显示第一页
    // 将中间的按钮显示为pageno
    // 第二个按钮和第6个按钮为折叠按钮
    //最后按钮的pageno = pageCount
    // 第三个按钮开始 pageno = pageNo - 2, pageNo - 1, pageNo, pageNo + 1, pageNo + 2
    pageBtns[0]->setPage(1);
    pageBtns[1]->setPage(pageNo - 2);
    pageBtns[2]->setPage(pageNo - 1);
    pageBtns[3]->setPage(pageNo);
    pageBtns[4]->setPage(pageNo + 1);
    pageBtns[5]->setPage(pageNo + 2);
    pageBtns[6]->setPage(pageCount);

    // 处理激活状态和折叠状态
    for (int i = 0; i < pageBtns.size(); i++)
    {
        if (pageNo == pageBtns[i]->getPage()){
            pageBtns[i]->setActive(true);
        }else{
            pageBtns[i]->setActive(false);
        }

        if (1 == i || 5 == i)
        {
            pageBtns[i]->setFolded(true);
        }else{
            pageBtns[i]->setFolded(false);
        }
    }
}

void Paginator::prevPage()
{
    if (1 == currentPage)
    {
        return ;
    }
    jumpToPage(currentPage - 1);
}

void Paginator::nextPage()
{
    if (pageCount == currentPage)
    {
        return ;
    }
    jumpToPage(currentPage + 1);
}

void Paginator::pageBtnClicked()
{
    // 获取触发该信号的按钮
    // 肯定是有按钮点击了才会进入到这个和函数 sender(); 可以获取该槽函数对应信号的槽函数
    auto pageno = static_cast<PageButton*>(sender())->getPage();
    jumpToPage(pageno);
}
