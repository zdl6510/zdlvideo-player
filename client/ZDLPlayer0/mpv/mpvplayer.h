#ifndef MPVPLAYER_H
#define MPVPLAYER_H

#include <QObject>
#include "client.h"
#include <QWidget>
class MpvPlayer : public QObject
{
    Q_OBJECT
public:
    explicit MpvPlayer( QWidget* videoRenderWnd = nullptr, QObject* parent = nullptr);
    ~MpvPlayer();
    // 处理具体的 mpv事件
    void handleMpvEvent(mpv_event* event);
    void startPlay(const QString& videoPath);
    void play();
    void pause();

    // 倍数播放
    void setPlaySpeed(double speed);

    // 设置静音
    void setMute(bool isMute);

    // 设置音量
    void setVolume(int64_t volume);

    // 实现seek功能
    void setCurrentPlayPosition(int64_t);
private slots:
    void onMpvEvents();
signals:
    // 当mpv触发时，在回调函数中发射该信号，由用户程序处理mpv的事件
    void mpvEvents();

    // 通知界面改变的那概念播放事件
    void playPositionChanged(int64_t seconds);
private:
    mpv_handle* mpv = nullptr;
};

#endif // MPVPLAYER_H
