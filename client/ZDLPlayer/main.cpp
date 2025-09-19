#include "zdlplayer.h"
#include "startuppage.h"
#include <QApplication>
// #include "test/testJson.h"
#include "./test/testHttp.h"
#include <cerrno>
#include <cstdio>


int main(int argc, char *argv[])
{
     QApplication a(argc, argv);
    // 先显示启动页面
    // startupPage startpg;
    // // 设置定时器，在后台加载完成后自动关闭开启临时界面
    // startpg.startTimer();
    // startpg.exec();

     // auto student = serialize();
     // Deserialize(student);

    network::NetClient httpClient;
     testHelloRequst(httpClient);
     testPingRequst(httpClient);
     // 程序主界面
     auto w = ZDLPlayer::getInstance();
     w->show();

    return a.exec();
}
