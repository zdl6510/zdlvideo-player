#ifndef PLAYERPAGE_H
#define PLAYERPAGE_H
#include <QFrame>
#include "bulletscreenitem.h"
#include "login.h"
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

    // 设置用户头像
    void setUserAvatar(QPixmap& userAvatar);

private:
    Ui::PlayerPage *ui;

    QPoint DragPoint;
    // 音量窗口
    Volume* volumeBox;

    // 倍数窗口
    playSpeed* speedBox;
    // 添加MpvPlayer的对象
    MpvPlayer* mpvplayer = nullptr;
    // 添加登录页面对象
    Login* login;

    // 判断当前的播放状态
    bool isPlay = false;

    // 正在播放视频的总时长
    // int64_t totalTime = 10;

    // 弹幕窗口相关的成员
    QDialog* barrageArea;
    QFrame* top, *middle, *bottom;

    // 控制弹幕的打开状态
    bool isBullet = true;
    // 保存视频的信息
    model::VideoInfo videoInfo;
    // 保存弹幕数据
    QHash<int64_t, QList<model::BarrageInfo>> barrages;
    bool isUpdatePlayNum = false; // 标记视频点赞数是否被更新
    bool isLike = false;          // 标记点赞信息是否被更新过
    int64_t likeCount;  // 标记点赞数

    QByteArray logUserAvatar;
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
    // 整个视频播放结束的槽函数
    void onEndOfPlayList();
    // 关闭按钮点击时
    void onQuitBtnClicked();
    // 用户头像点击
    void onUserAvatarBtnClicked();
private:
    void moveWindows(const QPoint& point);

    void setPlayStep(double stepRadio);

    // 布局弹幕的主窗口
    void initBarrageArea();
    // 构造弹幕数据
    void buildBulletScreenData();
    // 显示弹幕信息
    void showBulletScreen();

    // 更新页面信息
    void updateVideoInfoUI();
    // 更新视频播数
    void updatePlayNum();

signals:
    // 通过videobox更新界面中的播放数
    void incrementPlayNumber();
    void updateLikeNum(int64_t likeCount);
};

#endif // PLAYERPAGE_H
