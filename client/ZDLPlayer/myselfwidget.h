#ifndef MYSELFWIDGET_H
#define MYSELFWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QScrollBar>
#include "login.h"
namespace Ui {
class MyselfWidget;
}
//////////////////// AttentionButton类///////////////////////////
class AttentionButton:public QPushButton{
    Q_OBJECT
public:
    AttentionButton(QWidget* parent = nullptr);
    bool isAttention()const;
    void changeStatus(bool isattentioned);
private:
    bool isAtentionStatus = false ;// 是否被关注
};



//////////////////// MyselfWidget 类///////////////////////////
class MyselfWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MyselfWidget(QWidget *parent = nullptr);
    ~MyselfWidget();
    // 获取自己的信息
    void getMyselfInfo();
    // 加载用户的信息
    void loadMyself();
    // 获取其他用户的信息
    void getOtherUserInfo(const QString& userId);
    // 加载其他用户的信息
    void loadOtherUser(const QString& otherUserId);
private:
    void initUi();
    void initSlots();
    void hideWidget(bool isHide = true);
    // 获取视频用户列表
    void getUserVideoList(const QString& userId, int pageIndex);
    // 清空界面上的视频数据
    void clearVideoList();

signals:

    void switchUploadVideoPage(int pageIndex, const QString& videoPath);
private:
    Ui::MyselfWidget *ui;
    QString userId; // 如果为空就是设置自己的信息，是其他的用户则信息不为空！！！
    Login* login;
private slots:
    void onAvatarBtnClicked();
    void onSettingBtnClicked();
    void onUploadBtnClicked();
    // 获取当前用户的信息成功
    void getMyselfInfoDone();
    // 获取用户头像成功
    void getAvatarDone(const QString& fileId, const QByteArray& avatarData);
    // 注意：上传图片文件分为两个阶段完成
    // 1. 上传图片文件 --> 服务器返回fileId;
    void uploadAvatarDone1(const QString& fileId, QWidget* whichPage);
    // 2. 修改个人信息中的fileId;
    void uploadAvatarDone2();
    // 获取用户视频列表成功
    void getUserListDone(const QString& userId, const QString& whichPage);
    // 当垂直滚动条滑动到底部的时候，需要获取下一页的视频
    void onScrollAreaValueChanged(int value);
    void deleteVideo(const QString& videoId);
    // 删除视频完成
    void deleteVideoDone(const QString& videoId);
    // 获取其他用户成功
    void getOtherUserInfoDone();
    // 关注按钮点击
    void onAttentionBtnClicked();
    // 关注用户成功
    void newAttention(const QString& userId);
    // 取消关注成功
    void delAttention(const QString& userId);
    void onNickNameBtnClicked();
    // 退出登录
    void onQuitBtnClicked();
    // 退出登录成功
    void logoutDone();
    // 修改昵称成功
    void setNicknameDone(const QString& nickname);
};

#endif // MYSELFWIDGET_H
