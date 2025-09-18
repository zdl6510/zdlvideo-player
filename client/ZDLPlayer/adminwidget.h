#ifndef ADMINWIDGET_H
#define ADMINWIDGET_H

#include <QWidget>

namespace Ui {
class AdminWidget;
}

class AdminWidget : public QWidget
{
    Q_OBJECT

public:
    explicit AdminWidget(QWidget *parent = nullptr);
    ~AdminWidget();

private slots:
    void onCheckBtnClicked();

    void onRoleBtnClicked();

private:
    Ui::AdminWidget *ui;

    // 按钮未选中
    const QString inactiveTabStyle = "QPushButton{"
                                     "background-color:#ffffff;"
                                     "font-family:微软雅黑;"
                                     "font-size:14px;"
                                     "color:#666666;"
                                     "border:none;"
                                     "border-bottom:2px solid #f5f6f8;}";

    const QString activeTabStyle = "QPushButton{"
                                   "background-color:#ffffff;"
                                   "font-family:微软雅黑;"
                                   "font-size:14px;"
                                   "color:#666666;"
                                   "border:none;"
                                   "border-bottom:2px solid #3eceff;}";
};

#endif // ADMINWIDGET_H
