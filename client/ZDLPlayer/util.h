#ifndef UTIL_H
#define UTIL_H

#define TEST_UI
#include <cstdio>
#include <cerrno>
#include <QString>
#include <QFileInfo>
#include <QPainterPath>
#include <QPainter>
#include <QDebug>
// #include <QFileDialog>
#include <QIcon>
#include <QPixmap>
#include <QString>
// 从文件路径中提取文件名
static inline QString getFileName(const QString& filePath)
{
    QFileInfo fileinfo(filePath);
    return fileinfo.fileName();
}

// 封装日志宏
#define TAG QString("[%1:%2]").arg(getFileName(__FILE__), QString::number(__LINE__))

#define LOG() qDebug().noquote() << TAG

/*
    qdebug() << "输出信息
    LOG() << " 输出信息"
*/
// zdl:: 现在需要对QFileDialog进行封装， 让后续的操作更加的方便
// 1. 读文件
inline static QByteArray loadFileToByteArray(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QFile::ReadOnly))
    {
        LOG() << "read file open error";
        return QByteArray();
    }

    QByteArray content = file.readAll();
    file.close();
    return content;
}
// 2. 写文件
inline static void writeByteArrayToFile(const QString& fileName, const QByteArray& content)
{
    QFile file(fileName);
    if (!file.open(QFile::WriteOnly))
    {
        LOG() << "write file open error";
        return ;
    }
    file.write(content);
    file.flush();
    file.close();
}
inline static QIcon makeCircleIcon(const QByteArray& imageData, int radius = 30)
{
    QPixmap pixmap;
    pixmap.loadFromData(imageData);
    if (pixmap.isNull() == true) {return QIcon();}
    // 对图片进行缩放 -- IgnoreAspectRatio 忽略宽高比
    // --SmoothTransformation 平滑的图像拉伸算法

    pixmap = pixmap.scaled(radius * 2, radius * 2, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    QIcon icon(pixmap);

    // 现在对图标进行裁剪处理
    // 首先需要创建绘图设备（画布）--透明
    QPixmap output = QPixmap(pixmap.size());
    output.fill(Qt::transparent);// 设置画布背景
    QPainter painter(&output);
    painter.setRenderHint(QPainter::Antialiasing);


    // 创建一个圆形的裁剪路径
    QPainterPath path;
    path.addEllipse(0, 0, radius * 2, radius * 2);
    // 设置裁剪路径，裁剪路径的作用，限制绘制操作的范围，只有再裁剪路径内的区域才会被裁剪
    painter.setClipPath(path);

    painter.drawPixmap(0, 0, pixmap);
    return QIcon(output);
}

static QString secondsToTime(int64_t sec)
{
    QString time;
    if (sec / 60 / 60)
    {
        time += QString::asprintf("%02lld", sec / 60 / 60);
    }

    // 拼接分和秒
    time += QString::asprintf("%02lld:%02lld", sec / 60, sec % 60);

    return time;
}

template<class K, class V>
void printHash(const QHash<K, V> hash)
{
    auto it = hash.begin();
    while (it != hash.end())
    {
        LOG() << it.key() << ":" << it.value();
        it++;
    }
}

template<class K, class V>
void printHash(const QHash<K, QList<V>> hash)
{
    auto it = hash.begin();
    while (it != hash.end())
    {
        LOG() << it.key() << ":" << it.value()[0].text;
        it++;
    }
}

static QString int2String(int64_t value)
{
    if (value < 10000)
    {
        return QString::number(value);
    }
    else{
        return QString::asprintf("%.1lf万", value / 1000.0);
    }
}
static QString int2String2(int64_t value)
{
    if (value < 10000)
    {
        return QString::number(value);
    }
    else{
        return QString::asprintf("%.2lf万", value / 1000.0);
    }
}
// hide email
static QString hideEmail(const QString& email){
    auto pos = email.indexOf("@");

    return email.left(3) + QString(pos - 3, '*') + email.mid(pos);
}
#endif // UTIL_H
