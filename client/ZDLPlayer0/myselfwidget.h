#ifndef MYSELFWIDGET_H
#define MYSELFWIDGET_H

#include <QWidget>
#include <QPushButton>
namespace Ui {
class MyselfWidget;
}

class MyselfWidget : public QWidget
{
    Q_OBJECT

public:
    explicit MyselfWidget(QWidget *parent = nullptr);
    ~MyselfWidget();
private:
    void initUi();
signals:
    void switchUploadVideoPage(int pageIndex);
private:
    Ui::MyselfWidget *ui;
private slots:
    void onAvatarBtnClicked();
    void onSettingBtnClicked();
    void onUploadBtnClicked();


};

#endif // MYSELFWIDGET_H
