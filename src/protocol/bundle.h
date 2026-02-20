#ifndef BUNDLE_H
#define BUNDLE_H

#include <QString>
#include <QList>
#include <qglobal.h>

// 📦 BundleItem：集装箱里的一件小包裹
struct BundleItem {
    QString absolutePath; // 物理硬盘上的真实路径 (发货用)
    QString relativePath; // 相对路径 (比如 "照片/旅游/1.jpg"，收货建文件夹用)
    qint64 size;          // 这个文件多大
};

// 🚢 Bundle：集装箱本箱
class Bundle
{
public:
    Bundle();

    // 往集装箱里塞单个文件
    void addFile(const QString& filePath, const QString& relativePath = "");
    
    // 🌟 往集装箱里塞整个文件夹！它会自动把里面的所有文件掏出来
    void addDirectory(const QString& dirPath, const QString& baseDir = "");

    // 获取这批货的总大小
    qint64 totalSize() const;
    
    // 获取这批货的所有清单
    QList<BundleItem> items() const;
    
    // 判断集装箱是不是空的
    bool isEmpty() const;
    
    // 清空集装箱
    void clear();

private:
    QList<BundleItem> items_;
    qint64 totalSize_;
};

#endif // BUNDLE_H