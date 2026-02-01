#ifndef HOMPAGEWIDGET_H
#define HOMPAGEWIDGET_H

#include <QWidget>
#include "util.h"
#include<QPushButton>
#include "./model/datacenter.h"
#include <QVBoxLayout>
#include <videobox.h>
namespace Ui {
class HomPageWidget;
}

//向服务器获取视频列表的方式
enum VideoListStyle{
    AllStyle,   // 所有视频类型
    KindStyle,
    TagStyle,
    SearchStyle
};

class HomPageWidget : public QWidget
{
    Q_OBJECT

public:
    explicit HomPageWidget(QWidget *parent = nullptr);
    ~HomPageWidget();
    void initKindAndTag();

    QPushButton* buildSelectBtn(QWidget* parent, const QString& color, const QString& text);

    void resetTags(const QList<QString>& tags);
private slots:
    // 分类按钮点击
    void onKindClicked(QPushButton* clickedKindBtn);
    // 标签按钮点击
    void onTagBtnClicked(QPushButton* clickedTagBtn);
    void initRefreshAndTotop();
    void initVideo();
    // 置顶按钮点击
    void onTopBtnClicked();

    // 文本为标签的分类点击之后
    void onKindsBtnClicked();

    // 文本为标签的按钮点击之后
    void onTagsBtnClicked();
    // 刷新按钮点击
    void onReafreshBtnClickde();
    // 获取所有视频的槽函数
    void updateVideoList();
    void initSlots();
    // 清空gridLayout中的原有的元素
    void clearLayoutVideos();
    // 搜索视频
    void onSearchVideoList(const QString& searchText);
    // qscrollBar::valuechanged信号的槽函数
    void onScrollBarValueChanged(int value);
private:
    Ui::HomPageWidget *ui;
    // 前期的数据显示需要，当model模块实现后废除
    QHash<QString, QList<QString>> tags;
    // 某个分类下的视频
    QString curKind;
    // 获取标签下的视频
    QString curTag;
    // 标记最近一次获取视频列表的方式
    VideoListStyle videoListStyle;
};

#endif // HOMPAGEWIDGET_H
