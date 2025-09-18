#include "datacenter.h"

namespace model {

DataCenter* DataCenter::instance = nullptr;
DataCenter *DataCenter::getInstance()
{
    if (nullptr == instance)
    {
        instance = new DataCenter();
    }
    return instance;
}

const KindAndTag *DataCenter::getKindAndTagClassPtr()
{
    if (nullptr == kindAndTag)
    {
        kindAndTag = new KindAndTag();
    }
    return kindAndTag;
}

DataCenter::~DataCenter()
{
    delete kindAndTag;
}

DataCenter::DataCenter(QObject *parent)
    : QObject{parent}
{

}

}
