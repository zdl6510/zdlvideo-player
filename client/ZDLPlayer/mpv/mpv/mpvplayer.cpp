#include "mpvplayer.h"
#include "../../
MpvPlayer::MpvPlayer(QObject *parent, QWidget* videoRenderWnd )
    : QObject{parent}
{}

MpvPlayer::~MpvPlayer()
{
    // 设置程序区域
    // LC_NUMERIC 设置数字格式
    std::setlocale(LC_NUMERIC, "C");

    // 创建mp实例
    mpv  = mpv_create();
    if (nullptr == mpv)
    {
        LOG() << "mpv 实例创建失败";
        return ;
    }

}


