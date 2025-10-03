#ifndef UPLOADVIDEOPAGE_H
#define UPLOADVIDEOPAGE_H

#include <QWidget>
#include "./model/datacenter.h"
#include "./mpv/mpvplayer.h"
#include "toast.h"
namespace Ui {
class UploadVideoPage;
}

class UploadVideoPage : public QWidget
{
    Q_OBJECT

public:
    explicit UploadVideoPage(QWidget *parent = nullptr);
    ~UploadVideoPage();
    // 设置上传文件名称
    void setVideoTitle(const QString& videoPath);
private slots:
    void onCommitBtnClicked();
    void onLineEditTextChanged(const QString& text);
    void onPlainEditTextChanged();
    void onChangeBtnClicked();

    // qComboBox 中的选项发生变化对应的槽函数
    void onUpdataTags(const QString&);
    // 上传视频完成
    void onUploadVideoDone(const QString& videoId);
    // 获取视频总时长的完成
    void getDurationDone(int64_t duration);
private:
    void addTagsByKind(const QString& kind);
    // 上传视频的封面
    void uploadPhoto(const QString& photoPath);
    // 重置界面数据
    void resetPage();
private:
    Ui::UploadVideoPage *ui;
    QString videoFileId;
    bool isUploadVideoOk = false;
    QString videoPath;
    bool isUploadPhotoOk = false;
    QString coverImageId;
    MpvPlayer* mpvPlayer = nullptr;
    bool isDurationOk = false;
    int64_t duration;
signals:
    void switchMyselfPage(int pageId);

};

#endif // UPLOADVIDEOPAGE_H
