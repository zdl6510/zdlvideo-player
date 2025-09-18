#include "playspeed.h"
#include "ui_playspeed.h"
#include "util.h"
playSpeed::playSpeed(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::playSpeed)
{
    ui->setupUi(this);
    // 现在将playerSpeed 窗口设置为弹出窗口
    setWindowFlags(Qt::Popup | Qt::FramelessWindowHint);
    // 但是在设置之后，这个窗口就会变成，顶层窗口，没有父窗口
    setAttribute(Qt::WA_TranslucentBackground);
    // ui->volumeBox->installEventFilter(this);

    // 接下来绑定各个倍速按钮的槽函数
    connect(ui->speed20, &QPushButton::clicked, this, &playSpeed::onPlay20Clicked);
    connect(ui->speed15, &QPushButton::clicked, this, &playSpeed::onPlay15Clicked);
    connect(ui->speed10, &QPushButton::clicked, this, &playSpeed::onPlay10Clicked);
    connect(ui->speed05, &QPushButton::clicked, this, &playSpeed::onPlay05Clicked);
}

playSpeed::~playSpeed()
{
    delete ui;
}

void playSpeed::onPlay20Clicked()
{
    emit setPlayspeed(2.0);
}

void playSpeed::onPlay15Clicked()
{
    emit setPlayspeed(1.5);
}

void playSpeed::onPlay10Clicked()
{
    emit setPlayspeed(1.0);
}

void playSpeed::onPlay05Clicked()
{
    emit setPlayspeed(0.5);
}
