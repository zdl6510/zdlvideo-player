#ifndef HOMPAGEWIDGET_H
#define HOMPAGEWIDGET_H

#include <QWidget>
#include "util.h"
#include<QPushButton>
#include "./model/datacenter.h"
#include <QVBoxLayout>
namespace Ui {
class HomPageWidget;
}

class HomPageWidget : public QWidget
{
    Q_OBJECT

public:
    explicit HomPageWidget(QWidget *parent = nullptr);
    ~HomPageWidget();
    void initKindAndTag();

    QPushButton* buildSelectBtn(QWidget* parent, const QString& color, const QString& text);

    void resetTags(const QList<QString>& tags);

    // 分类按钮点击
    void onKindClicked(QPushButton* clickedKindBtn);
    // 标签按钮点击
    void onTagBtnClicked(QPushButton* clickedTagBtn);
    void initRefreshAndTotop();
    void initVideo();
    // 置顶按钮点击
    void onTopBtnClicked();
    // 刷新按钮点击
    void onReafreshBtnClickde();

private:
    Ui::HomPageWidget *ui;
    // 前期的数据显示需要，当model模块实现后废除
    // QHash<QString, QList<QString>> tags;
};

#endif // HOMPAGEWIDGET_H
