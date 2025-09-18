#include "playslider.h"
#include "util.h"
#include "ui_playslider.h"
#include <qevent.h>

playSlider::playSlider(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::playSlider)
{
    ui->setupUi(this);
    playProgress = 0;
}

playSlider::~playSlider()
{
    delete ui;
}

void playSlider::mousePressEvent(QMouseEvent *event)
{
    // 当鼠标左键按下时，需要记录当前鼠标的 x位置和当前的播放进度
    if (event->button() == Qt::LeftButton)
    {
        playProgress = event->pos().x();
        moveSlider();
        return ;
    }
    QWidget::mousePressEvent(event);
}

void playSlider::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
    {
        playProgress = event->pos().x();
        moveSlider();

        emit setPlayProgress(static_cast<double>(playProgress) / ui->inLine->width());
        return ;
    }
    QWidget::mouseReleaseEvent(event);
}

void playSlider::mouseMoveEvent(QMouseEvent *event)
{
    // 检测鼠标的位置是否在播放进度条的窗口中
    if (!this->geometry().contains(event->pos()))
    {
        LOG() << event->pos();
        return ;
    }
    // 鼠标的位置在进度条窗口中
    //LOG() << "move there";
    if (event->buttons() == Qt::LeftButton)
    {
        playProgress = event->pos().x();
        if (playProgress < 0)
        {
            playProgress = 0;
        }
        //LOG() << "move there 1";
        int maxWidth = this->width();
        if (playProgress > maxWidth)
        {
            playProgress = maxWidth;
        }
        moveSlider();
        return ;
    }
    QWidget::mouseMoveEvent(event);
}

void playSlider::moveSlider()
{
    // 更改 inline wdiget的宽度
    ui->outLine->setGeometry(ui->outLine->x(), ui->outLine->y(), playProgress, ui->outLine->height());
}


void playSlider::setPlayStep(double stepRadio)
{

    // LOG() << "现在的播放占比是: " << stepRadio;
    playProgress = stepRadio * ui->inLine->width();
    moveSlider();
}
