#ifndef BITPLAYERMOCKSERVER_H
#define BITPLAYERMOCKSERVER_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class BitPlayerMockServer;
}
QT_END_NAMESPACE

class BitPlayerMockServer : public QWidget
{
    Q_OBJECT

public:
    BitPlayerMockServer(QWidget *parent = nullptr);
    ~BitPlayerMockServer();

private:
    Ui::BitPlayerMockServer *ui;
};
#endif // BITPLAYERMOCKSERVER_H
