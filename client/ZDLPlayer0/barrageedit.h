#ifndef BARRAGEEDIT_H
#define BARRAGEEDIT_H
#include <QLineEdit>
#include <QWidget>
#include <QPushButton>
class barrageEdit : public QLineEdit
{
    Q_OBJECT
public:
    explicit barrageEdit(QWidget *parent = nullptr);
private:
    QPushButton* sendBtn;
private slots:
    void onSendBtnClicked();

signals:
    void sendBulletScreen(const QString& text);
signals:
};

#endif // BARRAGEEDIT_H
