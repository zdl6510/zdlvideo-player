#include "bitplayermockserver.h"
#include "ui_bitplayermockserver.h"

BitPlayerMockServer::BitPlayerMockServer(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::BitPlayerMockServer)
{
    ui->setupUi(this);
}

BitPlayerMockServer::~BitPlayerMockServer()
{
    delete ui;
}
