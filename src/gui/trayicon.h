/*
 * TrayIcon：系统托盘图标与右键菜单。
 *
 * 【优化】
 *  - 支持选择文件夹发送（调用 sendFiles，Bundle 内部递归扫描）
 *  - 新增"设置设备名"菜单项
 *  - 连接失败时弹出托盘通知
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
    TrayIcon(DeviceDiscovery* discovery, TransferManager* transfer,
             QObject* parent = nullptr);
    ~TrayIcon();

    void show();

private slots:
    void updateDeviceMenu();
    void onSendToDeviceTriggered();
    void onOpenDirectoryTriggered();
    void onRenameDeviceTriggered();        // 【新增】修改设备名
    void onTransferError(const QString& filename, const QString& errorMsg); // 【新增】错误通知
    void onQuitTriggered();

private:
    DeviceDiscovery*  discovery_;
    TransferManager*  transfer_;

    QSystemTrayIcon*  trayIcon_;
    QMenu*            contextMenu_;
    QMenu*            sendMenu_;
};

#endif // TRAY_ICON_H
