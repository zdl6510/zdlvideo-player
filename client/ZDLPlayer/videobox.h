#ifndef VIDEOBOX_H
#define VIDEOBOX_H
#include <QMenu>
#include <QWidget>
#include "playerpage.h"
#include "util.h"
#include <QDir>
#include "./model/data.h"
#include "./model/DataCenter.h"
namespace Ui {
class VideoBox;
}

class VideoBox : public QWidget
{
    Q_OBJECT

public:
    explicit VideoBox(model::VideoInfo& videoInfo, QWidget *parent = nullptr);
    ~VideoBox();
    bool eventFilter(QObject* watched, QEvent* event);
    // 是否显示 ... 按钮， 该按主要是删除我的界面中的视频
    void showMoreBtn(bool isShow);

private:

    void updateVideoInfoUi();

    void setVideoDuration(int64_t duration);

    const QString int2DoubleString(int64_t x)
    {
        // LOG() << "x = " << x;
        QString retString;
        if (x < 10000)
        {
            retString =  QString::number(x);
        }
        else{
            retString =  QString::asprintf("%.1lf万", x / 10000.0);
        }
        // LOG() << retString;
        return retString;
    }

    // 设置视频封面
    void setVideoImage(const QString& photoFileId);

    // 重写painEvent事件, 避免图片平铺重叠显示
    void paintEvent(QPaintEvent* event);

    // 设置用户头像的
    void setUserAvatar(const QString& userAvatarId);

private:
    Ui::VideoBox *ui;
    PlayerPage* playerPage;
    model::VideoInfo videoInfo;
    QPixmap videoCoverImage; // 视频封面图
    QPixmap userAvatar;
private slots:
    void onPlayClicked();
    void getVideoImageData(const QString&, QByteArray imageData);
    // 设置用户界面成功的函数
    void getUserAvatarDone(const QString&, QByteArray imageData);;
    // 获取弹幕成功的槽函数
    void getVideoBarrageSuccess(const QString& videoId);
    // ...按钮的菜单显示
    void onMoreBtnClicked();
signals:
    // 发送删除视频数据的信号，让 myselfWidget and MainPage来处理这样的操作
    void deleteVideo(const QString& videoId);

};

#endif // VIDEOBOX_H
