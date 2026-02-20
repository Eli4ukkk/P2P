#include <QSettings>
#include <QUuid>
#include <QHostInfo>
#include <QStandardPaths>
#include <QDir>
// 宏定义配置项的 Key
#define KEY_DEVICE_NAME "Device/Name"
#define KEY_DEVICE_UUID "Device/UUID"
#define KEY_DOWNLOAD_DIR "Transfer/DownloadDirectory"

#include "settings.h"

QString Settings::deviceName()
{
    QSettings settings;
    // 如果没有存过名字，就默认使用计算机的主机名
    return settings.value(KEY_DEVICE_NAME, QHostInfo::localHostName()).toString();
}

void Settings::setDeviceName(const QString& name)
{
    QSettings settings;
    settings.setValue(KEY_DEVICE_NAME, name);
}

QString Settings::deviceUUID()
{
    QSettings settings;
    QString uuid = settings.value(KEY_DEVICE_UUID).toString();
    
    // 如果是第一次运行，没有 UUID，就生成一个并永久保存！
    if (uuid.isEmpty()) {
        uuid = QUuid::createUuid().toString();
        settings.setValue(KEY_DEVICE_UUID, uuid);
    }
    return uuid;
}

QString Settings::downloadDirectory()
{
    QSettings settings;
    // 如果没有设置过下载目录，默认使用系统的 "下载 (Downloads)" 文件夹，加上 NitroShare
    QString defaultPath = QStandardPaths::writableLocation(QStandardPaths::DownloadLocation) + "/NitroShare";
    
    QString path = settings.value(KEY_DOWNLOAD_DIR, defaultPath).toString();
    
    // 确保目录物理存在
    QDir dir(path);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    return path;
}

void Settings::setDownloadDirectory(const QString& path)
{
    QSettings settings;
    settings.setValue(KEY_DOWNLOAD_DIR, path);
}
