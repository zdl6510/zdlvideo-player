#ifndef PLAYSPEED_H
#define PLAYSPEED_H

#include <QWidget>

namespace Ui {
class playSpeed;
}

class playSpeed : public QWidget
{
    Q_OBJECT

public:
    explicit playSpeed(QWidget *parent = nullptr);
    ~playSpeed();
private slots:
    void onPlay20Clicked();
    void onPlay15Clicked();
    void onPlay10Clicked();
    void onPlay05Clicked();
private:
    Ui::playSpeed *ui;

signals:
    // 设置倍数信号
    void  setPlayspeed(double);
};

#endif // PLAYSPEED_H
