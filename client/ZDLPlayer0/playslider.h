#ifndef PLAYSLIDER_H
#define PLAYSLIDER_H

#include <QWidget>

namespace Ui {
class playSlider;
}

class playSlider : public QWidget
{
    Q_OBJECT

public:
    explicit playSlider(QWidget *parent = nullptr);
    ~playSlider();
        void setPlayStep(double stepRadio);
private:
    // 重写基类鼠标按下和拖拽的功能
    virtual void mousePressEvent(QMouseEvent* event);
    virtual void mouseReleaseEvent(QMouseEvent* event);
    virtual void mouseMoveEvent(QMouseEvent* event);

    void moveSlider();

private:
    Ui::playSlider *ui;
    int playProgress;

signals:
    void setPlayProgress(double playRatio);
};

#endif // PLAYSLIDER_H
