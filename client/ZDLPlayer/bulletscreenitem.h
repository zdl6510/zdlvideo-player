#ifndef BULLETSCREENITEM_H
#define BULLETSCREENITEM_H

#include <QWidget>
#include <QFrame>
#include <QLabel>
#include <QPropertyAnimation>
struct BulletScreenInfo{
    QString _userId;// 发送弹幕的用户id
    QString _videoId; // 弹幕内容
    int64_t _playTime; // 发送弹幕时视频当前的播放时间
    QString _text; // 弹幕内容

    BulletScreenInfo(const QString& userId = "", int64_t playTime = 0, const QString& text = "弹幕来袭"):
        _userId(userId), _playTime(playTime), _text(text)
    {

    }
};

class BulletScreenItem : public QFrame
{
    Q_OBJECT
public:
    explicit BulletScreenItem(QWidget *parent = nullptr);

    // 设置弹幕中的文本
    void setBulletScreenText(const QString& text);
    // 设置弹幕的头像
    void setBulletScreenIcon(const QPixmap& pixmap);
    //
    void setBulletScreenAnimation(int x, int daration);
    // 设置动画开启
    void startAnimation();
    // 暂时设置为共有变量，探查位置
    QLabel* imageLabel; // 弹幕中的用户头像
signals:


private:
    QLabel* text;   // 弹幕中的文本

    QPropertyAnimation* animation; // 设置动画指针
};

#endif // BULLETSCREENITEM_H
