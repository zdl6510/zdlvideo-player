#ifndef VOLUME_H
#define VOLUME_H
#include "util.h"
#include <QWidget>

namespace Ui {
class Volume;
}

class Volume : public QWidget
{
    Q_OBJECT

public:
    explicit Volume(QWidget *parent = nullptr);
    ~Volume();
    void onMuteBtnClicked();
    const int getVolume()const ;
private slots:


private:
    bool eventFilter(QObject* watched, QEvent* event);
    void calVolume();
private:
    Ui::Volume *ui;
       bool isMute = true;
    int volume = 34;

signals:
    void setMute(bool);

    // 音量设置信号
    void setVolume(int volume);
};

#endif // VOLUME_H
