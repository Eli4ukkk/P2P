<<<<<<< HEAD
=======
#include "bundle.h"
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
#include <QFileInfo>
#include <QDir>
#include <QDebug>

<<<<<<< HEAD
#include "bundle.h"
=======
Bundle::Bundle() : totalSize_(0)
{
}
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1

void Bundle::addFile(const QString& filePath, const QString& relativePath)
{
    QFileInfo info(filePath);
    if (!info.exists() || !info.isFile()) {
<<<<<<< HEAD
        qDebug() << "[Bundle] 文件不存在或不是普通文件:" << filePath;
=======
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
        return;
    }

    BundleItem item;
    item.absolutePath = info.absoluteFilePath();
<<<<<<< HEAD
    item.relativePath = relativePath.isEmpty() ? info.fileName() : relativePath;
    item.size         = info.size();

    items_.append(item);
    totalSize_ += item.size;
=======
    
    // 如果没有指定相对路径，就直接用文件名
    if (relativePath.isEmpty()) {
        item.relativePath = info.fileName();
    } else {
        item.relativePath = relativePath;
    }
    
    item.size = info.size();

    items_.append(item);
    totalSize_ += item.size; // 累加总大小
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

void Bundle::addDirectory(const QString& dirPath, const QString& baseDir)
{
    QDir dir(dirPath);
    if (!dir.exists()) return;

<<<<<<< HEAD
    QString prefix = baseDir.isEmpty() ? dir.dirName() : baseDir;

    QFileInfoList list = dir.entryInfoList(
        QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot
    );

    for (const QFileInfo& info : list) {
        if (info.isFile()) {
            addFile(info.absoluteFilePath(), prefix + "/" + info.fileName());
        } else if (info.isDir()) {
            addDirectory(info.absoluteFilePath(), prefix + "/" + info.fileName());
        }
    }
}
=======
    // 确定基础目录名，如果是第一次调这个函数，baseDir 就是文件夹本身的名字
    QString currentBase = baseDir;
    if (currentBase.isEmpty()) {
        currentBase = dir.dirName();
    }

    // 列出文件夹里的所有东西（排除掉特殊的 "." 和 ".."）
    QFileInfoList list = dir.entryInfoList(QDir::Files | QDir::Dirs | QDir::NoDotAndDotDot);

    for (const QFileInfo& info : list) {
        if (info.isFile()) {
            // 如果是文件，拼好相对路径塞进去 (例如: "照片/1.jpg")
            QString relPath = currentBase + "/" + info.fileName();
            addFile(info.absoluteFilePath(), relPath);
        } 
        else if (info.isDir()) {
            // 🌟 核心魔法：如果是文件夹，就递归调用自己！
            QString nextBase = currentBase + "/" + info.fileName();
            addDirectory(info.absoluteFilePath(), nextBase);
        }
    }
}

qint64 Bundle::totalSize() const
{
    return totalSize_;
}

QList<BundleItem> Bundle::items() const
{
    return items_;
}

bool Bundle::isEmpty() const
{
    return items_.isEmpty();
}

void Bundle::clear()
{
    items_.clear();
    totalSize_ = 0;
}
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
