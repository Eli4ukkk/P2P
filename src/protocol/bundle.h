<<<<<<< HEAD
/*
 * Bundle：传输任务的"货单"。
 *
 * 把用户选择的文件/文件夹，统一打平成 BundleItem 列表，
 * 每个 item 携带绝对路径（发送用）和相对路径（接收端还原目录结构用）。
 *
 * 接口：
 *   addFile(filePath, relativePath="")
 *   addDirectory(dirPath, baseDir="")   — 递归扫描，支持嵌套文件夹
 *   items() / totalSize() / isEmpty() / clear()
 */
=======
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
#ifndef BUNDLE_H
#define BUNDLE_H

#include <QString>
#include <QList>
<<<<<<< HEAD
#include <QtGlobal>

struct BundleItem {
    QString absolutePath;
    QString relativePath;
    qint64  size;
};

class Bundle
{
public:
    Bundle() : totalSize_(0) {}

    void addFile(const QString& filePath, const QString& relativePath = "");
    void addDirectory(const QString& dirPath, const QString& baseDir = "");

    QList<BundleItem> items()     const { return items_;     }
    qint64            totalSize() const { return totalSize_;  }
    bool              isEmpty()   const { return items_.isEmpty(); }
    void              clear()           { items_.clear(); totalSize_ = 0; }

private:
    QList<BundleItem> items_;
    qint64            totalSize_;
};

#endif // BUNDLE_H
=======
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
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
