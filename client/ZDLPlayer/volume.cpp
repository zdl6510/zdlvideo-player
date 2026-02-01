#include "volume.h"

#include "ui_volume.h"

Volume::Volume(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Volume)
{
    ui->setupUi(this);
    // 现在将volume 窗口设置为弹出窗口
    setWindowFlag(Qt::Popup);
    // 但是在设置之后，这个窗口就会变成，顶层窗口，没有父窗口

    ui->volumeBox->installEventFilter(this);

    connect(ui->muteBtn, &QPushButton::clicked, this, &Volume::onMuteBtnClicked);
}

Volume::~Volume()
{
    delete ui;
}

bool Volume::eventFilter(QObject *watched, QEvent *event)
{
    if (ui->volumeBox == watched)
    {
        if (event->type() == QEvent::MouseButtonPress)
        {
            calVolume();
            int volume = ui->outLine->height() / (double)145 * 100;
            emit setVolume(volume);
        }
        else if (event->type() == QEvent::MouseButtonRelease)
        {

        }
        else if (event->type() == QEvent::MouseMove)
        {
            calVolume();
            int volume = ui->outLine->height() / (double)145 * 100;
            emit setVolume(volume);
        }
        return true;
    }

    return QObject::eventFilter(watched, event);
}

void Volume::calVolume()
{
    // 获取鼠标点击的 y坐标,该位置是基于屏幕的全局坐标

    int y = ui->volumeBox->mapFromGlobal(QCursor().pos()).y();
    LOG() << y;

    // 验证y的正确性 y = [5, 150]
    y = y < 5 ? 5 : y;
    y = y > 150 ? 150 : y;

    ui->outLine->setGeometry(ui->outLine->x(), y, ui->outLine->width(), 150 - y);

    // 更新volumeBtn的位置
    // 为了防止当 outLine的y坐标为150时，按钮的一般显示不出来的问题
    int volumeBtnY = ui->outLine->y()- ui->volumeBtn->height() / 2;
    if (volumeBtnY > 140)
    {
        volumeBtnY = 140;
    }
    ui->volumeBtn->move(ui->volumeBtn->x(), volumeBtnY);

}

void Volume::onMuteBtnClicked()
{
    // 此时就发送一个信号
    emit setMute(isMute);
    if (isMute) ui->muteBtn->setStyleSheet("border-image:url(:/images/PlayPage/quxiaojingyin.png)");
    else ui->muteBtn->setStyleSheet("border-image:url(:/images/PlayPage/jingyin.png)");
    isMute = !isMute;
}

const int Volume::getVolume() const
{
    return volume;
}

