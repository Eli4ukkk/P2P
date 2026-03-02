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
#ifndef BUNDLE_H
#define BUNDLE_H

#include <QString>
#include <QList>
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
