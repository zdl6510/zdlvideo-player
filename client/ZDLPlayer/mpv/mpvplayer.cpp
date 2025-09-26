#include <cerrno>
#include "mpvplayer.h"
#include "util.h"
#include <cstdio>
#include <cstring>
static void wakeup(void* ctx)
{

    // 创建mp实例
    auto mpv = static_cast<MpvPlayer*>(ctx);
    emit mpv->mpvEvents();
}
MpvPlayer::MpvPlayer( QWidget* videoRenderWnd , QObject *parent)
    : QObject{parent}
{
    // 设置程序区域
    // LC_NUMERIC 设置数字格式
    // "C" 语言的默认时区
    std::setlocale(LC_NUMERIC, "C");
    mpv  = mpv_create();
    if (nullptr == mpv)
    {
        LOG() << "mpv 实例创建失败";
        return ;
    }
    // 设置视频的渲染窗口 -- 将窗口的id告知mpv
    int64_t wid = videoRenderWnd->winId();
    mpv_set_option(mpv, "wid", MPV_FORMAT_INT64, &wid);

    // 实现界面的视频播放信号的同步，我们需要订阅 time-pos的属性
    mpv_observe_property(mpv, 0, "time-pos", MPV_FORMAT_INT64);
    // 设置mpv施加能触发时的回调函数
    mpv_set_wakeup_callback(mpv, wakeup, this);

    connect(this, &MpvPlayer::mpvEvents, this, &MpvPlayer::onMpvEvents);
    // 初始化 mpv示例
    if (mpv_initialize(mpv) < 0)
    {
        LOG() << "初始化失败";
        mpv_destroy(mpv);
    }


    // 默认将视频的播放设置为非静音模式
    setMute(false);
}

MpvPlayer::~MpvPlayer()
{
    if(mpv)
    {
        mpv_terminate_destroy(mpv);
    }
}

void MpvPlayer::handleMpvEvent(mpv_event *event)
{
    switch (event->event_id) {
    case MPV_EVENT_SHUTDOWN:
    {
        LOG() << "mpv_event_shutDown" ;
        mpv_terminate_destroy(mpv);
        mpv = nullptr;
        break;
    }
    case MPV_EVENT_PROPERTY_CHANGE:
    {

        // 在没有播放视频的时候，这个属性依旧可能触发，所以我们需要将这样的 property->data == nullptr的情况
        // 过滤掉

        // 属性发生变化的信号标识，现在需要捕获的信号是不是 time-pos,
        // 在property中的字段name， 是char* 所以比较类型的时候需要使用strcmp
        auto eventProperty = static_cast<mpv_event_property*>(event->data);
        if (eventProperty->data == nullptr) return ;
        if (0 == strcmp(eventProperty->name, "time-pos"))
        {
            // 获取当前分片的起始时间
            double segmentStartTime = 0;
            mpv_get_property(mpv, "demuxer-start-time", MPV_FORMAT_DOUBLE, &segmentStartTime);
            // 获取当前分片内的播放时间
            double segmentCurentTime = 0;
            mpv_get_property(mpv, "time-pos", MPV_FORMAT_DOUBLE, &segmentCurentTime);

            curPlayTime = static_cast<int64_t> (segmentStartTime + segmentCurentTime) - 1;
            // int64_t secs = *seconds;
            // 发生信号，通知界面更新当前的播放时间；
            emit playPositionChanged(curPlayTime);
        }
        break;
    }
    case MPV_EVENT_END_FILE:
    {
        auto endFile = static_cast<mpv_event_end_file*>(event->data);
        if (endFile->reason == MPV_END_FILE_REASON_EOF){
            // 检测是否是最后一个视频分片播放结束
            int64_t playListCount = -1;
            int64_t playListPos = -1;

            mpv_get_property(mpv, "playlist-count", MPV_FORMAT_INT64, &playListCount);
            mpv_get_property(mpv, "playlist-pos", MPV_FORMAT_INT64, &playListPos);

            if (playListPos > 0 && playListPos == playListCount - 1)
            {
                LOG() << "整个视频的分片播放结束";
                // 发射一个信号表示所有的分片
                emit endOfPlayList();
            }else{
                LOG() << "单个播放分片结束";
            }
        }
        break;
    }
    default:
        break;
    }
}

void MpvPlayer::startPlay(const QString &videoPath)
{
    // 发送加载视频的命令来播放放视频
    const QByteArray filename = videoPath.toLocal8Bit();
    const char* args[] = {"loadfile", filename.data(), NULL};
    mpv_command_async(mpv, 0, args);
}

void MpvPlayer::play()
{
    int pause = 0;
    mpv_set_property_async(mpv, 0, "pause", MPV_FORMAT_FLAG, &pause);

}

void MpvPlayer::pause()
{
    int pause = 1;
    mpv_set_property_async(mpv, 0, "pause", MPV_FORMAT_FLAG, &pause);
}

void MpvPlayer::setPlaySpeed(double speed)
{
    mpv_set_property_async(mpv, 0, "speed", MPV_FORMAT_DOUBLE, &speed);
}

void MpvPlayer::setMute(bool isMute)
{
    int flag = isMute ? 1 : 0;
    mpv_set_property_async(mpv, 0, "mute", MPV_FORMAT_FLAG, &flag);
}

void MpvPlayer::setVolume(int64_t volume)
{
    mpv_set_property_async(mpv, 0, "volume", MPV_FORMAT_INT64, &volume);
    // LOG() << "setVolume" ;
}

void MpvPlayer::setCurrentPlayPosition(int64_t seconds)
{
    mpv_set_property_async(mpv, 0, "time-pos", MPV_FORMAT_INT64, &seconds);
    LOG() << seconds;
}

int64_t MpvPlayer::getCurPlayTime() const
{
    return curPlayTime;
}

void MpvPlayer::onMpvEvents()
{
    // 循环处理所有事件，直到mpv事件队列为0
    while (mpv)
    {
        mpv_event* event = mpv_wait_event(mpv, 0);
        if (MPV_EVENT_NONE == event->event_id)
        {
            break;
        }

        // 获取到具体的事件
        handleMpvEvent(event);
    }
}


