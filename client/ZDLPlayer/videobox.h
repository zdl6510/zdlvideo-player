#ifndef VIDEOBOX_H
#define VIDEOBOX_H

#include <QWidget>
#include "playerpage.h"
#include "util.h"
#include <QDir>
#include "./model/data.h"
namespace Ui {
class VideoBox;
}

class VideoBox : public QWidget
{
    Q_OBJECT

public:
    explicit VideoBox(const model::VideoInfo& videoInfo, QWidget *parent = nullptr);
    ~VideoBox();
    bool eventFilter(QObject* watched, QEvent* event);

private:
    void onPlayClicked();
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
private:
    Ui::VideoBox *ui;
    PlayerPage* playerPage;
    model::VideoInfo videoInfo;
};

#endif // VIDEOBOX_H
