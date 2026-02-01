#include "videobox.h"
#include "hompagewidget.h"
#include "ui_hompagewidget.h"
#include<QPushButton>
#include <QScrollBar>
HomPageWidget::HomPageWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::HomPageWidget)
{
    ui->setupUi(this);
    initKindAndTag();
    initRefreshAndTotop();
    initVideo();
    initSlots();
}

HomPageWidget::~HomPageWidget()
{
    delete ui;
}

void HomPageWidget::initKindAndTag()
{
    // QList<QString> kinds = {"历史", "美食", "游戏", "科技", "运动", "动物", "旅行", "电影"};
    // 获取分类
    auto datacenter = model::DataCenter::getInstance();
    auto kindAndTags = datacenter->getKindAndTagClassPtr();
    auto kinds = kindAndTags->getAllKinds();
    // 先来创建分类按钮
    QPushButton* kindBtn = kindBtn = buildSelectBtn(ui->classifys, "#3eceff", "分类");
    kindBtn->setObjectName("kindBtn");
    ui->classifyHLayout->addWidget(kindBtn);
    connect(kindBtn, &QPushButton::clicked, this, &HomPageWidget::onKindsBtnClicked);
    // 具体的分类按钮
    for (auto& kind : kinds)
    {
        auto kindItemBtn = buildSelectBtn(ui->classifys, "#222222", kind);
        ui->classifyHLayout->addWidget(kindItemBtn);

        // 给分类按钮绑定槽函数：
        connect(kindItemBtn, &QPushButton::clicked, this, [=](){

            onKindClicked(kindItemBtn);
        });
    }
    ui->classifyHLayout->setSpacing(8);

}

QPushButton* HomPageWidget::buildSelectBtn(QWidget *parent, const QString &color, const QString &text)
{
    auto btn = new QPushButton(text, parent);
    btn->setStyleSheet("color:" + color);
    btn->setMinimumHeight(26);
    // 18 是文本按钮到边界的距离
    btn->setFixedWidth(text.size() * 16 + 18 + 18);
    return btn;
}

void HomPageWidget::resetTags(const QList<QString> &tags)
{
    // 创建标签的说明
    auto tag = buildSelectBtn(ui->labels, "#666666", "标签");
    tag->setObjectName("tagBtn");
    ui->labelHLayout->addWidget(tag);
    connect(tag, &QPushButton::clicked, this, &HomPageWidget::onTagsBtnClicked);
    // 创建具体的每一个标签
    for (auto& tagText : tags)
    {
        auto tagItem = buildSelectBtn(ui->labels, "#666666", tagText);
        ui->labelHLayout->addWidget(tagItem);

        connect(tagItem, &QPushButton::clicked, this, [=](){

            onTagBtnClicked(tagItem);
        });
    }
    ui->labelHLayout->setSpacing(4);
}

void HomPageWidget::onKindClicked(QPushButton *clickedKindBtn)
{
    // 如果相同的分类按钮被点击，就不需要再重新获取
    if (curKind == clickedKindBtn->text())
    {
        return;
    }
    curKind = clickedKindBtn->text();
    // 在点击了新的分类之后就需要重新更新标签不能再使用旧的标签
    curTag = "";
    //设置当前被点击的按钮
    clickedKindBtn->setStyleSheet("background-color:#f1fdff;"
                               "color:#3eceff");

    // 清除之前点击过的高亮显示
    // 获取所有的分类按钮
    auto btnAll = ui->classifys->findChildren<QPushButton*>();
    for (auto&kindBtn : btnAll)
    {
        if (kindBtn != clickedKindBtn)
        {
            kindBtn->setStyleSheet("color:#222222;");
        }
    }
    // 先删除当前分类布局中的所有的标签
    auto tagAll = ui->labels->findChildren<QPushButton*>();
    for (auto& tagBtn : tagAll)
    {
        ui->labelHLayout->removeWidget(tagBtn);
        // 这个方法是将这个布局其中的widget删除，但是不会将widget删除掉，所以一般会需要我们进行手动删除！
        delete tagBtn;
    }
    //重新添加新分类的标签
    auto datacenter = model::DataCenter::getInstance();
    auto kindAndTags = datacenter->getKindAndTagClassPtr();
    resetTags(kindAndTags->getTagsByKind(clickedKindBtn->text()).keys());



    // 界面上可能已经有存在的数据了
    // 重新获取视频的数据时，需要将数据清空；
    clearLayoutVideos();

    videoListStyle = KindStyle;
    // 从服务器获取该分类下的所有视频
    datacenter->getAllVideolistInKindAsync(kindAndTags->getKindId(
        clickedKindBtn->text()));
}

void HomPageWidget::onTagBtnClicked(QPushButton *clickedTagBtn)
{
    if (curTag == clickedTagBtn->text())
    {
        return ;
    }
    curTag = clickedTagBtn->text();
    // 被点击的标签设置为高亮
    clickedTagBtn->setStyleSheet("background-color:#f1fdff;"
                           "color");
    // 获取当前分类的所有标签
    auto tagBtns = ui->labels->findChildren<QPushButton*>();
    for (auto& tagBtn : tagBtns)
    {
        if (tagBtn != clickedTagBtn)
        tagBtn->setStyleSheet("color:#666666;");
    }
    // 在获取新的视频数据之前我们需要将界面上旧的视频数据清空
    clearLayoutVideos();
    // 到服务器获取该标签下的视频
    auto datacenter = model::DataCenter::getInstance();
    auto kindAndTagPtr = datacenter->getKindAndTagClassPtr();

    // 在客户端发送获取相应标签下的视频
    // atttention!! curtag可能是空字符串
    auto kinds = kindAndTagPtr->getAllKinds();
    if (curKind.isEmpty())
    {
        curKind = kinds[0];
    }
    videoListStyle = TagStyle;
    datacenter->getAllVideolistInTagAsync(kindAndTagPtr->getTagId(curKind, curTag));
}

void HomPageWidget::initRefreshAndTotop()
{
    // 先创建一个 widget
    auto refreshTopWdiget = new QWidget(this);
    refreshTopWdiget->setStyleSheet("QPushButton{border-radius:21px;"
                                    "border:none;"
                                    "background-color:rgba(221, 221, 221, 0.4);}"
                                    "QPushButton:hover{"
                                    "background-color:rgba(102, 102, 102, 0.4)}");
    refreshTopWdiget->setFixedSize(42, 94);
    auto layout = new QVBoxLayout(refreshTopWdiget);

    // 创建按钮
    auto topBtn = new QPushButton(this);
    topBtn->setFixedSize(42, 42);
    topBtn->setStyleSheet("border-image:url(:/images/homePage/zhiding.png);");
    layout->addWidget(topBtn);
    auto refreshBtn = new QPushButton(refreshTopWdiget);
    refreshBtn->setFixedSize(42, 42);
    refreshBtn->setStyleSheet("border-image:url(:/images/homePage/shuaxin.png);");
    layout->addWidget(refreshBtn);

    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    refreshTopWdiget->move(1278, 618);
    // 通过这一步，将整个 widget 移动到我们的可见范围区域，再初始化的时候，如果没有设置初始化的位置，他就不会显示在可见区域！


    // 现在需要绑定信号操函数
    connect(topBtn, &QPushButton::clicked, this, &HomPageWidget::onTopBtnClicked);
    connect(refreshBtn, &QPushButton::clicked, this, &HomPageWidget::onReafreshBtnClickde);
}

void HomPageWidget::initVideo()
{
    // for (int i = 0; i < 16; i++)
    // {
    //     auto videoBox = new VideoBox();

    //     // gridelayout 中一行显示4个视频
    //     // 0 1 2 3
    //     // 4 5 6 7
    //     ui->videoGridLayout->addWidget(videoBox, i / 4, i % 4);

    // }
    // 默认获取所有类型的视频列表
    videoListStyle = AllStyle;
    // 在重新获取到视频列表之后，我们需要将垂直滚动条设置到顶部
    ui->videoScroll->verticalScrollBar()->setValue(0);
    // QGrideLayout 中的视频以左上角对齐
    ui->videoGridLayout->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    // 在初始情况下，我们默认构造了视频，现在我们要从服务器上获取视频
    auto dataCenter = model::DataCenter::getInstance();
    dataCenter->getAllVideoListAsync();


}

void HomPageWidget::onTopBtnClicked()
{
    ui->videoScroll->verticalScrollBar()->setValue(0);
}

void HomPageWidget::onKindsBtnClicked()
{
    // 只展示分类按钮不展示的标签按钮，将所有的标签按钮删除掉
    auto tagsBtn = ui->labels->findChildren<QPushButton*>();
    for (auto tagBtn : tagsBtn){
        ui->labelHLayout->removeWidget(tagBtn);
        delete tagBtn;
    }
    // 先清空界面上的旧视频
    clearLayoutVideos();
    // 将所有的分类按钮样式设置为未点击的样式
    QList<QPushButton*> kindBtns = ui->classifys->findChildren<QPushButton*>();
    for (auto& kindBtn : kindBtns){
        kindBtn->setStyleSheet("color : #222222;");
    }
    // 让文本为分类的按钮高亮
    QPushButton* kind = ui->classifys->findChild<QPushButton*>("kindBtn");
    kind->setStyleSheet("color : #3eceff;"
                        "background-color : #f1fdff");
    // 分类按钮点击获取所有的视频列表
    curKind = "";
    curTag = "";
    videoListStyle = AllStyle;
    auto dataCenter = model::DataCenter::getInstance();
    dataCenter->getAllVideoListAsync();
}

void HomPageWidget::onTagsBtnClicked()
{
    // 文本为标签的按钮被点击之后，获取该标签下的所有视频列表
    // 先清空这个界面的视频
    clearLayoutVideos();


    // 重置所有的标签按钮的样式
    if (auto tagBtns = ui->labels->findChildren<QPushButton*>(); tagBtns.size()){
    for (auto& tagBtn : tagBtns){
        tagBtn->setStyleSheet("color:#666666");
    }
    auto tag = ui->labels->findChild<QPushButton*>("tagBtn");
    tag->setStyleSheet("background-color: #f1fdff;"
                       "color : #3eceff");
    }

    // 接下来获取到当前所有的标签视频
    curTag = "";
    videoListStyle = TagStyle;
    // 获取到数据中心的示例
    auto datacenter = model::DataCenter::getInstance();
    // 获取到当前的tagid
    auto kindAndTag = datacenter->getKindAndTagClassPtr();
    // 通过函数的指针指标获取到当前的页面的kindid
    auto kindid = kindAndTag->getKindId(curKind);
    // 现在可以在数据中心获取到当前的视频列表
    datacenter->getAllVideolistInKindAsync(kindid);
}





void HomPageWidget::onReafreshBtnClickde()
{
    // 在获取之前先将界面上旧的视频清除掉
    clearLayoutVideos();
    // 重新再服务器上获取视频
    auto datacenter = model::DataCenter::getInstance();
    auto kindAndTag = datacenter->getKindAndTagClassPtr();
        switch (videoListStyle) {
        case AllStyle:
            datacenter->getAllVideoListAsync();
            break;
        case KindStyle:
            datacenter->getAllVideolistInKindAsync(kindAndTag->getKindId(curKind));

            break;
        case TagStyle:
            datacenter->getAllVideolistInTagAsync(kindAndTag->getTagId(curKind, curTag));
            break;
        case SearchStyle:
            datacenter->getAllVideolistSearchAsync(ui->search->text());
            break;
        default:
            LOG() << "暂不支持这样的类型";
            break;
    }
}

void HomPageWidget::updateVideoList()
{
    // 获取视频列表
    auto dataCenter = model::DataCenter::getInstance();
    auto videoList = dataCenter->getVideoListPtr()->getVideoList();
    LOG() << "从服务器上获取了：" << videoList.size() << " 个视频";
    for (int i = ui->videoGridLayout->count(); i < videoList.size(); i++)
    {
        // 构建视频显示框 videoBox
        // LOG() << videoList[i].videoDesc << ":" << videoList[i].likeCount;
        LOG() << "视频标号: " << i << " " << videoList[i].videoTitle << ":" << videoList[i].videoFileId;
        auto videoBox = new VideoBox(videoList[i]);
        ui->videoGridLayout->addWidget(videoBox, i / 4, i % 4);
    }
}

void HomPageWidget::initSlots()
{
     auto dataCenter = model::DataCenter::getInstance();
    // 获取所有视频列表
    connect(dataCenter, &model::DataCenter::getAllVideoListDone, this, [&](){
        updateVideoList();
    });
     // 获取分类标签的视频列表
    connect(dataCenter, &model::DataCenter::getAllVideolistInKindDone, this, [&](){
        updateVideoList();
    });
    // 绑定标签视频列表
    connect(dataCenter, &model::DataCenter::getAllVideolistInTagDone, this, [&](){
        updateVideoList();
    });
    // 绑定搜索框的信号
    connect(ui->search, &SearchLineEdit::searchVideo, this, &HomPageWidget::onSearchVideoList);
    // 绑定获取搜索视频列表完成的信号槽
    connect(dataCenter, &model::DataCenter::getAllVideolistSearchDone, this, &HomPageWidget::updateVideoList);
    // 绑定QScrollBar下的valueChange信号
    connect(ui->videoScroll->verticalScrollBar(), &QScrollBar::valueChanged, this, &HomPageWidget::onScrollBarValueChanged);
}

void HomPageWidget::clearLayoutVideos()
{
    auto videoItem = ui->videoGridLayout->takeAt(0);
    if (videoItem && videoItem->widget())
        delete videoItem->widget();
    if (videoItem)
        delete videoItem;

    while ((videoItem = ui->videoGridLayout->takeAt(0)) != nullptr)
    {
        delete videoItem->widget();
        delete videoItem;
    }

    // 还需要清空datacenter中的旧数据
    auto datacenter = model::DataCenter::getInstance();
    datacenter->getVideoListPtr()->clearVideoList();
    // 视频清空之后，直接将verticalScrollBar设置到最顶部
    ui->videoScroll->verticalScrollBar()->setValue(0);
}

void HomPageWidget::onSearchVideoList(const QString& searchText)
{
    // 清空界面上的旧数据
    clearLayoutVideos();

    // 清空所有的分类和标签的标记
    curKind = "";
    curTag = "";

    // 重置所有分类按钮的状态，并选中文本为分类的按钮
    QList<QPushButton*> kindBtns = ui->classifys->findChildren<QPushButton*>();
    for (auto& kindBtn : kindBtns){
        kindBtn->setStyleSheet("color : #222222;");
    }
    auto kind = ui->classifys->findChild<QPushButton*>("kindBtn");
    kind->setStyleSheet("background-color: #f1fdff;"
                        "color : #3eceff");
    // 重置所有标签按状态，并选中文本为标签的按钮
    if (auto tagBtns = ui->labels->findChildren<QPushButton*>(); tagBtns.size()){
        for (auto& tagBtn : tagBtns){
        tagBtn->setStyleSheet("color:#666666");
    }
    auto tag = ui->labels->findChild<QPushButton*>("tagBtn");
    tag->setStyleSheet("background-color: #f1fdff;"
                        "color : #3eceff");
    }
    // 向服务器获取搜索视频的列表
    videoListStyle = SearchStyle;
    auto datacenter = model::DataCenter::getInstance();
    datacenter->getAllVideolistSearchAsync(searchText);
    perror("searchVideoList");
}

void HomPageWidget::onScrollBarValueChanged(int value)
{
    auto datacenter = model::DataCenter::getInstance();
    // 如果该分类下的所有视频已经全部获取了，就不用再获取了
    auto videoListPtr = datacenter->getVideoListPtr();
    if (videoListPtr->getVideoTotalCount() == videoListPtr->getVideoCount())
    {
        return ;
    }
    // 当垂直滚动条滑动到最下面的时候，自动获取下一页的视频

    auto kindAndTag = datacenter->getKindAndTagClassPtr();
    if (value == ui->videoScroll->verticalScrollBar()->maximum())
    {
        switch (videoListStyle) {
        case AllStyle:
            datacenter->getAllVideoListAsync();
            break;
        case KindStyle:
            datacenter->getAllVideolistInKindAsync(kindAndTag->getKindId(curKind));

            break;
        case TagStyle:
            datacenter->getAllVideolistInTagAsync(kindAndTag->getTagId(curKind, curTag));
            break;
        case SearchStyle:
            datacenter->getAllVideolistSearchAsync(ui->search->text());
            break;
        default:
            LOG() << "暂不支持这样的类型";
            break;
        }
    }
}
