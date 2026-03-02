<<<<<<< HEAD
/*
 * Settings：全局配置的静态读写接口。
 * 依赖 main.cpp 中设置好 OrganizationName / ApplicationName。
 *
 * 接口：
 *   deviceName()  / setDeviceName(name)
 *   deviceUUID()                          — 首次运行自动生成并持久化
 *   downloadDirectory() / setDownloadDirectory(path)
 */
=======
/* 
解决IP变化，NAME一样的问题，存UID。获取/设置保存路径。获取.色织设备名。
deviceName()，setDeviceName(name)，deviceUUID()，downloadDirectory()，setDownloadDirectory(path)。
再main中设置注册表。主动发送信息，让对方机子识别我们。有的接口(函数)提供参数，供自己类得函数使用。

职责：避免IP变化，NAME一样得问题，将uid存起来。获取/设置保存路径。获取.色织设备名。
*/
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
#ifndef SETTINGS_H
#define SETTINGS_H

#include <QString>

<<<<<<< HEAD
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
=======
// 使用静态方法，方便全局调用
class Settings
{
public:
    // 获取/设置 设备名称 (例如: "我的笔记本")
    static QString deviceName();
    static void setDeviceName(const QString& name);

    // 获取 设备全局唯一标识符 (UUID)，只需生成一次，永久保存
    static QString deviceUUID();

    // 获取/设置 默认下载目录
    static QString downloadDirectory();
    static void setDownloadDirectory(const QString& path);
};

#endif // SETTINGS_H
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
