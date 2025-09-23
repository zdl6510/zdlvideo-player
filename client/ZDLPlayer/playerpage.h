#ifndef PLAYERPAGE_H
#define PLAYERPAGE_H
#include <QFrame>
#include "bulletscreenitem.h"
#include "./mpv/mpvplayer.h"
#include <QWidget>
#include <QDialog>
#include "volume.h"
#include "playspeed.h"
#include "util.h"
#include "./model/data.h"
namespace Ui {
class PlayerPage;
}

class PlayerPage : public QWidget
{
    Q_OBJECT

public:
    explicit PlayerPage(model::VideoInfo& videoInfo, QWidget *parent = nullptr);
    ~PlayerPage();


    // 鼠标按下事件
    virtual void mousePressEvent(QMouseEvent* event);

    // 鼠标移动事件
    virtual void mouseMoveEvent(QMouseEvent* event);

    void startPlaying();

private:
    Ui::PlayerPage *ui;

    QPoint DragPoint;
    // 音量窗口
    Volume* volumeBox;

    // 倍数窗口
    playSpeed* speedBox;
    // 添加MpvPlayer的对象
    MpvPlayer* mpvplayer = nullptr;

    // 判断当前的播放状态
    bool isPlay = false;
    // 记录这个视频的播放时长
    double playTime;

    // 正在播放视频的总时长
    // int64_t totalTime = 10;

    // 弹幕窗口相关的成员
    QDialog* barrageArea;
    QFrame* top, *middle, *bottom;
    // 弹幕数据，在当前时间所有的弹幕，因为在一个时间下会有多条弹幕
    QMap<int64_t, QList<BulletScreenInfo>> bulletscreens;
    // 控制弹幕的打开状态
    bool isBullet = true;
    // 保存视频的信息
    model::VideoInfo videoInfo;
private slots:

    void onVolumeBtnClicked();
    void onPlaySpeedClicked();
    void onlikeImageBtnClicked();
    void onplayBtnCicked();
    void onPlaySpeedChanged(double speed);
    void onMuteChanged(bool);
    void onVolumeChanged(int volume);
    void onPlayerPositionChanged(int64_t seconds);
    void onSetPlayProgress(double playRatio);
    void onBulletScreenBtnClicked();

    // 发射弹幕的函数
    void onSendBulletScreenBtnClicked(const QString& text);
private:
    void moveWindows(const QPoint& point);

    void setPlayStep(double stepRadio);

    // 布局弹幕的主窗口
    void initBarrageArea();
    // 构造弹幕数据
    void buildBulletScreenData();
    // 显示弹幕信息
    void showBulletScreen();
};

#endif // PLAYERPAGE_H
