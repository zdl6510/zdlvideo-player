#ifndef CHECKTABLEITEM_H
#define CHECKTABLEITEM_H

#include <QWidget>
#include "./model/data.h"
#include "./model/datacenter.h"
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
private:
    Ui::CheckTableItem *ui;
    model::VideoInfo videoInfo;
    QHash<QString, QString> styleSheet;
};

#endif // CHECKTABLEITEM_H
