#include <QFileInfo>
#include <QDir>
#include <QDebug>

#include "bundle.h"

void Bundle::addFile(const QString& filePath, const QString& relativePath)
{
    QFileInfo info(filePath);
    if (!info.exists() || !info.isFile()) {
        qDebug() << "[Bundle] 文件不存在或不是普通文件:" << filePath;
        return;
    }

    BundleItem item;
    item.absolutePath = info.absoluteFilePath();
    item.relativePath = relativePath.isEmpty() ? info.fileName() : relativePath;
    item.size         = info.size();

    items_.append(item);
    totalSize_ += item.size;
}

void Bundle::addDirectory(const QString& dirPath, const QString& baseDir)
{
    QDir dir(dirPath);
    if (!dir.exists()) return;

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
