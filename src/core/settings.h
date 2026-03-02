/*
 * Settings：全局配置的静态读写接口。
 * 依赖 main.cpp 中设置好 OrganizationName / ApplicationName。
 *
 * 接口：
 *   deviceName()  / setDeviceName(name)
 *   deviceUUID()                          — 首次运行自动生成并持久化
 *   downloadDirectory() / setDownloadDirectory(path)
 */
#ifndef SETTINGS_H
#define SETTINGS_H

#include <QString>

class Settings
{
public:
    static QString deviceName();
    static void    setDeviceName(const QString& name);

    static QString deviceUUID();

    static QString downloadDirectory();
    static void    setDownloadDirectory(const QString& path);
};

#endif // SETTINGS_H
