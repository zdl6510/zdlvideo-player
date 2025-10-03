#ifndef ZDLPLAYER_H
#define ZDLPLAYER_H

#include <QWidget>
#include <QDebug>
#include <QPoint>
#include <QMouseEvent>
QT_BEGIN_NAMESPACE
namespace Ui {
class ZDLPlayer;
}
QT_END_NAMESPACE

enum StackedWidgetPage{
    homepage, mypage, adminpage, uploadPage
};

class ZDLPlayer : public QWidget
{
    Q_OBJECT

public:

    ~ZDLPlayer();
    static ZDLPlayer* getInstance()
    {
        if (instance == nullptr)
        {
            instance = new ZDLPlayer();
        }
        return instance;
    }

    // 是否显示系统页面的切换按钮，
    void showSystemPageBtn(bool isShow);

    //切换到其他用户界面，即我的用户界面显示其他用户的信息
    void switchToUserInfoPage(const QString& userId);
    void onSwitchPageUI(int page);
private slots:
    void onSwitchPage(int pageId);
private:
        ZDLPlayer(QWidget *parent = nullptr);
    void InitUI();

    // 绑定信号槽
    void connectSignalAndSlot();

    // 鼠标单击和鼠标移动事件，（实现窗口的拖拽功能）
    void mousePressEvent(QMouseEvent* event);
    void mouseMoveEvent(QMouseEvent* event);

    // 重置页面切换按钮
    void resetSwitchBtnInfo(int pageId);
private:
    Ui::ZDLPlayer *ui;
    QPoint dragPos;
    static ZDLPlayer* instance;
};

#endif // ZDLPLAYER_H
