#ifndef TOAST_H
#define TOAST_H
#include <QDialog>
#include <QWidget>
#include <QTimer>
class Toast : public QWidget
{
    Q_OBJECT
public:
    //文本显示结束后，显示 widget窗口
    Toast(const QString& text = "", QWidget* widget = nullptr);
    static void showMessage(const QString& text);
    static void showMessage(const QString&, QWidget* widget);
private:
    void InitUI(const QString& text);
    // 启用计时器
    void startTimer(QWidget*);


private:
    QTimer *timer;
};

#endif // TOAST_H
