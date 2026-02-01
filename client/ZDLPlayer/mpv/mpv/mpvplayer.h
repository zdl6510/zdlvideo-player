#ifndef MPVPLAYER_H
#define MPVPLAYER_H

#include <QObject>
#include "./mpv/client.h"

class MpvPlayer : public QObject
{
    Q_OBJECT
public:
    explicit MpvPlayer(QObject *parent = nullptr, QWidget* videoRenderWnd = nullptr);
    ~MpvPlayer();
private slots:
    void onMpvEvents();
signals:
    // 当mpv出发事件时，在回调函数中发射该信号，由用户程序处理mpv事件
    void mpvEvents();
private:
    mpv_handle* mpv = nullptr;
};

#endif // MPVPLAYER_H
