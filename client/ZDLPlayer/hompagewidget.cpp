#include "videobox.h"
#include "hompagewidget.h"
#include "ui_hompagewidget.h"
#include<QPushButton>
HomPageWidget::HomPageWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::HomPageWidget)
{
    ui->setupUi(this);
    initKindAndTag();
    initRefreshAndTotop();
    initVideo();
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
    ui->classifyHLayout->addWidget(kindBtn);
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
    // 分类和该分类下所有标签映射
    auto tags = kindAndTags->getTagsByKind(kinds[0]).keys();
    // tags = {
    // {"历史", {"中国史", "世界史", "历史人物", "艺术", "文化", "奇闻"}},
    // {"美食", {"美食测评", "美食制作", "美食攻略", "美食记录", "探店", "水果", "海鲜"}},
    // {"游戏", {"游戏攻略", "单机游戏", "电子竞技", "手机游戏", "网络游戏", "游戏赛事","桌游棋牌"}},
    // {"科技", {"数码", "软件应用", "智能家居", "手机", "电脑", "人工智能", "基础设施"}},
    // {"运动", {"篮球", "足球", "乒乓球", "羽毛球", "健身", "竞技体育", "运动装备"}},
    //  {"动物", {"喵星人", "汪星人", "宠物知识", "动物资讯", "野生动物", "动物世界", "萌宠"}},
    // {"旅行", {"旅游攻略", "旅行Vlog", "自驾游", "交通", "环球旅行", "露营", "野外生存"}},
    // {"电影", {"电影解说", "电影推荐", "电影剪辑", "搞笑", "吐槽", "悬疑", "经典"}}};

    //  创建分类后的所有标签
     resetTags(tags);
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
    ui->labelHLayout->addWidget(tag);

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
}

void HomPageWidget::onTagBtnClicked(QPushButton *clickedTagBtn)
{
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
}

void HomPageWidget::initRefreshAndTotop()
{
    // 先创建一个 widget
    auto refreshTopWdiget = new QWidget(this);
    refreshTopWdiget->setStyleSheet("QPushButton{border-radius:21px;"
                                    "border:none;"
                                    "background-color:#dddddd;}"
                                    "QPushButton:hover{"
                                    "background-color:#666666}");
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
    for (int i = 0; i < 16; i++)
    {
        auto videoBox = new VideoBox();

        // gridelayout 中一行显示4个视频
        // 0 1 2 3
        // 4 5 6 7
        ui->videoGridLayout->addWidget(videoBox, i / 4, i % 4);

    }
}

void HomPageWidget::onTopBtnClicked()
{
    LOG() << "置顶按钮点击";
}

void HomPageWidget::onReafreshBtnClickde()
{
    LOG() << "刷新按钮点击";
}
