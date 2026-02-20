/* 
实现了前端(托盘图标)，前后端连接。
提供show()接口。
main函数里用它（用connect通过信号连接函数）。onOpenDirectoryTriggered()，updateMenu()，onSendToDeviceTriggered()，onQuitTriggered()。

实现前端，并且进行前后端连接。
*/
#ifndef TRAY_ICON_H
#define TRAY_ICON_H

#include <QObject>
#include <QSystemTrayIcon>
#include <QMenu>
#include <QAction>

#include "devicediscovery.h"
#include "transfermanager.h"

class TrayIcon : public QObject
{
    Q_OBJECT
public:
    TrayIcon(DeviceDiscovery* discovery, TransferManager* transfer, QObject *parent = nullptr);
    ~TrayIcon();

    void show();

private slots:
    void onOpenDirectoryTriggered(); // 🌟 新增：打开文件夹
    // 当雷达发现新人时，重建菜单
    void updateMenu();
    // 当点击“发送给某人”时
    void onSendToDeviceTriggered();
    // 点击“退出”
    void onQuitTriggered();

private:
    DeviceDiscovery* discovery_;
    TransferManager* transfer_;

    QSystemTrayIcon* trayIcon_;
    QMenu* contextMenu_;
    QMenu* sendMenu_; // 二级菜单：发送给 -> [设备列表]
};

#endif // TRAY_ICON_H