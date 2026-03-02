#include <QSettings>
#include <QUuid>
#include <QHostInfo>
#include <QStandardPaths>
#include <QDir>

#include "settings.h"

#define KEY_DEVICE_NAME  "Device/Name"
#define KEY_DEVICE_UUID  "Device/UUID"
#define KEY_DOWNLOAD_DIR "Transfer/DownloadDirectory"

QString Settings::deviceName()
{
    QSettings s;
    return s.value(KEY_DEVICE_NAME, QHostInfo::localHostName()).toString();
}

void Settings::setDeviceName(const QString& name)
{
    QSettings s;
    s.setValue(KEY_DEVICE_NAME, name.trimmed().isEmpty()
                                ? QHostInfo::localHostName()
                                : name.trimmed());
}

QString Settings::deviceUUID()
{
    QSettings s;
    QString uuid = s.value(KEY_DEVICE_UUID).toString();
    if (uuid.isEmpty()) {
        uuid = QUuid::createUuid().toString();
        s.setValue(KEY_DEVICE_UUID, uuid);
    }
    return uuid;
}

QString Settings::downloadDirectory()
{
    QSettings s;
    QString defaultPath = QStandardPaths::writableLocation(
                              QStandardPaths::DownloadLocation) + "/NitroShare";
    QString path = s.value(KEY_DOWNLOAD_DIR, defaultPath).toString();

    QDir dir(path);
    if (!dir.exists()) dir.mkpath(".");

    return path;
}

void Settings::setDownloadDirectory(const QString& path)
{
    QSettings s;
    s.setValue(KEY_DOWNLOAD_DIR, path);

    QDir dir(path);
    if (!dir.exists()) dir.mkpath(".");
}
