#ifndef STARTUPPAGE_H
#define STARTUPPAGE_H
#include <QTimer>
#include <QDialog>

class startupPage : public QDialog
{
    Q_OBJECT
public:
    explicit startupPage(QDialog *parent = nullptr);
    void startTimer();

private:
    void initSlots();

private:
    bool loginSuccess = false;
    bool mySelfInfoSuccess = false;
signals:
};

#endif // STARTUPPAGE_H
