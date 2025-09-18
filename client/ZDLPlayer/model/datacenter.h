#ifndef DATACENTER_H
#define DATACENTER_H


#include <QObject>
#include "data.h"
namespace model{

class DataCenter : public QObject
{
    Q_OBJECT
public:
    static DataCenter* getInstance();
    const KindAndTag* getKindAndTagClassPtr();
    // 析构函数
    ~DataCenter();
private:
    explicit DataCenter(QObject *parent = nullptr);

private:
    static DataCenter* instance;
    KindAndTag* kindAndTag = nullptr;
signals:
};
}



#endif // DATACENTER_H
