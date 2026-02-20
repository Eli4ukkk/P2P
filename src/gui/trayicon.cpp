#include <QApplication>
#include <QFileDialog> // 文件选择弹窗
#include <QDebug>
#include <QIcon>
#include <QStyle>
#include <QDesktopServices> // 🌟 引入桌面服务

#include "trayicon.h"
#include "settings.h" // 🌟 引入设置

TrayIcon::TrayIcon(DeviceDiscovery* discovery, TransferManager* transfer, QObject *parent)
    : QObject(parent),
      discovery_(discovery),
      transfer_(transfer)
{
    // 初始化托盘图标
    trayIcon_ = new QSystemTrayIcon(this);
    
    // ⚠️ 注意：这里最好找一个 png 图片放在 resources/icons/ 下
    // 如果暂时没有图片，这行代码可能导致图标是透明的（看不见）
    // 为了测试，我们可以用 Qt 自带的标准图标
    QIcon icon = QApplication::style()->standardIcon(QStyle::SP_ComputerIcon);
    trayIcon_->setIcon(icon);
    trayIcon_->setToolTip("NitroShare Lite - P2P 传书");

    // 初始化菜单
    contextMenu_ = new QMenu();
    
    // 1. 创建“发送给...”二级菜单
    sendMenu_ = new QMenu("发送文件给...", contextMenu_);
    // 设置图标（可选）
    sendMenu_->setIcon(QApplication::style()->standardIcon(QStyle::SP_ArrowUp));
    
    // 先加一个占位符
    QAction* emptyAction = new QAction("(暂无设备在线)", sendMenu_);
    emptyAction->setEnabled(false);
    sendMenu_->addAction(emptyAction);

    // 2. 添加菜单项
    contextMenu_->addMenu(sendMenu_);
    contextMenu_->addSeparator();

    // 🌟 新增：打开接收文件夹菜单项
    QAction* openDirAction = new QAction("打开接收文件夹", contextMenu_);
    connect(openDirAction, &QAction::triggered, this, &TrayIcon::onOpenDirectoryTriggered);
    contextMenu_->addAction(openDirAction);
    
    QAction* quitAction = new QAction("退出", contextMenu_);
    connect(quitAction, &QAction::triggered, this, &TrayIcon::onQuitTriggered);
    contextMenu_->addAction(quitAction);

    trayIcon_->setContextMenu(contextMenu_);

    // 连接雷达信号：通讯录变了，我就刷新菜单
    connect(discovery_, &DeviceDiscovery::deviceListUpdated, this, &TrayIcon::updateMenu);
}

TrayIcon::~TrayIcon()
{
}

void TrayIcon::show()
{
    trayIcon_->show();
    qDebug() << "✅ 系统托盘已启动";
}

void TrayIcon::updateMenu()
{
    // 清空旧的设备列表
    sendMenu_->clear();

    QMap<QString, QString> devices = discovery_->getOnlineDevices();

    if (devices.isEmpty()) {
        QAction* emptyAction = new QAction("(暂无设备在线)", sendMenu_);
        emptyAction->setEnabled(false);
        sendMenu_->addAction(emptyAction);
        return;
    }

    // 遍历所有在线设备，添加到菜单里
    for (auto it = devices.begin(); it != devices.end(); ++it) {
        QString uid = it.key();
        QString name = it.value();

        QAction* deviceAction = new QAction(name, sendMenu_);
        
        // 🌟 核心技巧：把 UID 藏在 Action 的 data 里
        deviceAction->setData(uid); 
        
        connect(deviceAction, &QAction::triggered, this, &TrayIcon::onSendToDeviceTriggered);
        sendMenu_->addAction(deviceAction);
    }
}

void TrayIcon::onSendToDeviceTriggered()
{
    // 1. 获取是点击了哪个设备
    QAction* action = qobject_cast<QAction*>(sender());
    if (!action) return;

    QString uid = action->data().toString();
    QHostAddress targetIp = discovery_->getDeviceIp(uid);
    QString name = action->text();

    if (targetIp.isNull()) {
        qDebug() << "❌ 错误：找不到设备 IP";
        return;
    }

    // 2. 弹出文件选择框，让用户选文件
    QStringList files = QFileDialog::getOpenFileNames(
        nullptr, 
        "选择要发送给 " + name + " 的文件"
    );

    if (files.isEmpty()) return;

    // 3. 调用大管家发送！
    qDebug() << "🚀 准备向" << name << "发送" << files.size() << "个文件...";
    transfer_->sendFiles(files, targetIp);
}

void TrayIcon::onQuitTriggered()
{
    QApplication::quit();
}

// 🌟 实现打开文件夹的功能 (注意：一定要有 TrayIcon:: 前缀)
void TrayIcon::onOpenDirectoryTriggered()
{
    // 获取下载路径
    QString path = Settings::downloadDirectory();
    
    // 呼出系统资源管理器打开这个路径
    QDesktopServices::openUrl(QUrl::fromLocalFile(path));
}
