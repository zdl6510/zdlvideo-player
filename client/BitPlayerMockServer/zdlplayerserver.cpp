#include "zdlplayerserver.h"
#include "./ui_zdlplayerserver.h"

BitPlayerServer::BitPlayerServer(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::BitPlayerServer)
{
    ui->setupUi(this);
}

BitPlayerServer::~BitPlayerServer()
{
    delete ui;
}
