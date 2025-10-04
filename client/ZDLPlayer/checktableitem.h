#ifndef CHECKTABLEITEM_H
#define CHECKTABLEITEM_H

#include <QWidget>
#include "./model/data.h"
#include "./model/datacenter.h"
#include "playerpage.h"
namespace Ui {
class CheckTableItem;
}

class CheckTableItem : public QWidget
{
    Q_OBJECT

public:
    explicit CheckTableItem(const model::VideoInfo& videoInfo ,QWidget *parent = nullptr);
    ~CheckTableItem();
private:
    void initStyleSheet();
    // 视频分娩按钮点击
    void onVideoBtnClicked();
private:
    Ui::CheckTableItem *ui;
    model::VideoInfo videoInfo;
    QHash<QString, QString> styleSheet;
    PlayerPage* playerPage;
    QPixmap userAvatar;
};

#endif // CHECKTABLEITEM_H
