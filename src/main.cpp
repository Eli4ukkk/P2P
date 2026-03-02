<<<<<<< HEAD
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
=======
#include <QApplication> // 🌟 改用 QApplication (支持 GUI)
#include <QDebug>
#include <QDir>
#include <QStyleFactory> // 可选：设置好看的风格

#include "devicediscovery.h"
#include "transfermanager.h"
#include "trayicon.h" // 引入托盘
#include "transferwindow.h"
#include "settings.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // 🌟 这三行极其重要！它们告诉 QSettings 把数据保存在哪里
    app.setOrganizationName("NitroShareTeam"); //windows linux
    app.setOrganizationDomain("nitroshare.net"); //mac
    app.setApplicationName("NitroShareLite"); //windows linux
    app.setQuitOnLastWindowClosed(false);

    qDebug() << "===== 🚀 程序启动 =====";
    qDebug() << "🛡️ 当前设备 UUID:" << Settings::deviceUUID();
    qDebug() << "🖥️ 当前设备名称:" << Settings::deviceName();
    qDebug() << "📂 接收文件保存至:" << Settings::downloadDirectory();

    // 1. 初始化业务层
    DeviceDiscovery discovery;
    TransferManager transferManager;

    // 🌟 2. 使用真实的下载目录（彻底抛弃之前的 savedata 临时目录寻找逻辑！）
    transferManager.setReceiveDirectory(Settings::downloadDirectory());

    // 3. 初始化界面层
    TrayIcon tray(&discovery, &transferManager);
    tray.show();

    // 4. 进度条窗口
    TransferWindow* progressWindow = new TransferWindow();
    QObject::connect(&transferManager, &TransferManager::transferStarted, progressWindow, &TransferWindow::showTransferStarted);
    QObject::connect(&transferManager, &TransferManager::transferProgress, progressWindow, &TransferWindow::updateProgress);
    QObject::connect(&transferManager, &TransferManager::transferFinished, progressWindow, &TransferWindow::showTransferFinished);

>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
    discovery.start();

    return app.exec();
}
