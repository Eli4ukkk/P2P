#include <QApplication>
#include <QDebug>

#include "settings.h"
#include "devicediscovery.h"
#include "transfermanager.h"
#include "trayicon.h"
#include "transferwindow.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    // QSettings 依赖这三个值确定存储位置
    app.setOrganizationName("NitroShareTeam");
    app.setOrganizationDomain("nitroshare.net");
    app.setApplicationName("NitroShareLite");
    // 最后一个窗口关闭时不退出（托盘程序标配）
    app.setQuitOnLastWindowClosed(false);

    qDebug() << "===== 🚀 NitroShare-Lite 启动 =====";
    qDebug() << "UUID  :" << Settings::deviceUUID();
    qDebug() << "Name  :" << Settings::deviceName();
    qDebug() << "SaveTo:" << Settings::downloadDirectory();

    // 1. 核心模块
    DeviceDiscovery discovery;
    TransferManager transferManager;
    transferManager.setReceiveDirectory(Settings::downloadDirectory());

    // 2. 界面：托盘
    TrayIcon tray(&discovery, &transferManager);
    tray.show();

    // 3. 界面：进度窗口
    TransferWindow progressWindow;

    QObject::connect(&transferManager, &TransferManager::transferStarted,
                     &progressWindow,  &TransferWindow::showTransferStarted);
    QObject::connect(&transferManager, &TransferManager::transferProgress,
                     &progressWindow,  &TransferWindow::updateProgress);
    QObject::connect(&transferManager, &TransferManager::transferFinished,
                     &progressWindow,  &TransferWindow::showTransferFinished);
    QObject::connect(&transferManager, &TransferManager::transferError,
                     &progressWindow,  &TransferWindow::showTransferError);

    // 4. 启动设备发现
    discovery.start();

    return app.exec();
}
