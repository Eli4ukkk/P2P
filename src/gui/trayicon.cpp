#include <QApplication>
<<<<<<< HEAD
#include <QFileDialog>
#include <QInputDialog>
#include <QMessageBox>
#include <QDesktopServices>
#include <QUrl>
#include <QDebug>
#include <QStyle>

#include "trayicon.h"
#include "settings.h"

TrayIcon::TrayIcon(DeviceDiscovery* discovery, TransferManager* transfer, QObject* parent)
    : QObject(parent),
      discovery_(discovery),
      transfer_(transfer),
      trayIcon_(new QSystemTrayIcon(this)),
      contextMenu_(new QMenu()),
      sendMenu_(new QMenu("发送文件/文件夹给..."))
{
    trayIcon_->setIcon(QIcon("F:/QtCode/NitroShare/P2P/resources/app.png"));
    trayIcon_->setToolTip("P2P 传书 - " + Settings::deviceName());

    // 初始化"发送"子菜单占位
=======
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
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
    QAction* emptyAction = new QAction("(暂无设备在线)", sendMenu_);
    emptyAction->setEnabled(false);
    sendMenu_->addAction(emptyAction);

<<<<<<< HEAD
    // 组装菜单
    contextMenu_->addMenu(sendMenu_);
    contextMenu_->addSeparator();

    QAction* openDirAction = new QAction("📂 打开接收文件夹", contextMenu_);
    connect(openDirAction, &QAction::triggered, this, &TrayIcon::onOpenDirectoryTriggered);
    contextMenu_->addAction(openDirAction);

    QAction* renameAction = new QAction("✏️ 修改设备名称", contextMenu_);
    connect(renameAction, &QAction::triggered, this, &TrayIcon::onRenameDeviceTriggered);
    contextMenu_->addAction(renameAction);

    contextMenu_->addSeparator();

=======
    // 2. 添加菜单项
    contextMenu_->addMenu(sendMenu_);
    contextMenu_->addSeparator();

    // 🌟 新增：打开接收文件夹菜单项
    QAction* openDirAction = new QAction("打开接收文件夹", contextMenu_);
    connect(openDirAction, &QAction::triggered, this, &TrayIcon::onOpenDirectoryTriggered);
    contextMenu_->addAction(openDirAction);
    
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
    QAction* quitAction = new QAction("退出", contextMenu_);
    connect(quitAction, &QAction::triggered, this, &TrayIcon::onQuitTriggered);
    contextMenu_->addAction(quitAction);

    trayIcon_->setContextMenu(contextMenu_);

<<<<<<< HEAD
    // 信号连接
    connect(discovery_, &DeviceDiscovery::deviceListUpdated,
            this,       &TrayIcon::updateDeviceMenu);

    connect(transfer_,  &TransferManager::transferError,
            this,       &TrayIcon::onTransferError);
=======
    // 连接雷达信号：通讯录变了，我就刷新菜单
    connect(discovery_, &DeviceDiscovery::deviceListUpdated, this, &TrayIcon::updateMenu);
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

TrayIcon::~TrayIcon()
{
<<<<<<< HEAD
    delete contextMenu_;
=======
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

void TrayIcon::show()
{
    trayIcon_->show();
<<<<<<< HEAD
    qDebug() << "[TrayIcon] 托盘已启动，设备名:" << Settings::deviceName();
}

void TrayIcon::updateDeviceMenu()
{
    sendMenu_->clear();

    QMap<QString, QString> devices = discovery_->getOnlineDevices();
=======
    qDebug() << "✅ 系统托盘已启动";
}

void TrayIcon::updateMenu()
{
    // 清空旧的设备列表
    sendMenu_->clear();

    QMap<QString, QString> devices = discovery_->getOnlineDevices();

>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
    if (devices.isEmpty()) {
        QAction* emptyAction = new QAction("(暂无设备在线)", sendMenu_);
        emptyAction->setEnabled(false);
        sendMenu_->addAction(emptyAction);
        return;
    }

<<<<<<< HEAD
    for (auto it = devices.cbegin(); it != devices.cend(); ++it) {
        QAction* action = new QAction("🖥️ " + it.value(), sendMenu_);
        action->setData(it.key());  // 把 uid 藏在 data 里
        connect(action, &QAction::triggered, this, &TrayIcon::onSendToDeviceTriggered);
        sendMenu_->addAction(action);
=======
    // 遍历所有在线设备，添加到菜单里
    for (auto it = devices.begin(); it != devices.end(); ++it) {
        QString uid = it.key();
        QString name = it.value();

        QAction* deviceAction = new QAction(name, sendMenu_);
        
        // 🌟 核心技巧：把 UID 藏在 Action 的 data 里
        deviceAction->setData(uid); 
        
        connect(deviceAction, &QAction::triggered, this, &TrayIcon::onSendToDeviceTriggered);
        sendMenu_->addAction(deviceAction);
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
    }
}

void TrayIcon::onSendToDeviceTriggered()
{
<<<<<<< HEAD
    QAction* action = qobject_cast<QAction*>(sender());
    if (!action) return;

    QString      uid      = action->data().toString();
    QHostAddress targetIp = discovery_->getDeviceIp(uid);
    QString      name     = action->text().remove("🖥️ ");

    if (targetIp.isNull()) {
        QMessageBox::warning(nullptr, "错误", "找不到设备 IP，请稍后重试");
        return;
    }

    // 弹出选择对话框，同时支持文件和文件夹
    QFileDialog dialog(nullptr, "选择要发送给 " + name + " 的文件或文件夹");
    dialog.setFileMode(QFileDialog::ExistingFiles);  // 可多选文件
    // 【注】Qt 标准对话框不支持同时选文件+文件夹，用两次弹窗解决
    QStringList files = dialog.selectedFiles();
    if (!dialog.exec()) return;
    files = dialog.selectedFiles();

    if (files.isEmpty()) return;

    qDebug() << "[TrayIcon] 发送" << files.size() << "项 →" << name;
    transfer_->sendFiles(files, targetIp);
}

void TrayIcon::onOpenDirectoryTriggered()
{
    QDesktopServices::openUrl(QUrl::fromLocalFile(Settings::downloadDirectory()));
}

void TrayIcon::onRenameDeviceTriggered()
{
    bool ok;
    QString newName = QInputDialog::getText(
        nullptr,
        "修改设备名称",
        "请输入新的设备名称：",
        QLineEdit::Normal,
        Settings::deviceName(),
        &ok
    );
    if (ok && !newName.trimmed().isEmpty()) {
        Settings::setDeviceName(newName.trimmed());
        trayIcon_->setToolTip("P2P 传书 - " + newName.trimmed());
        trayIcon_->showMessage("已更新", "设备名称已改为：" + newName.trimmed(),
                               QSystemTrayIcon::Information, 2000);
    }
}

void TrayIcon::onTransferError(const QString& filename, const QString& errorMsg)
{
    trayIcon_->showMessage(
        "传输失败",
        filename + "\n" + errorMsg,
        QSystemTrayIcon::Critical,
        4000
    );
}

=======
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

>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
void TrayIcon::onQuitTriggered()
{
    QApplication::quit();
}
<<<<<<< HEAD
=======

// 🌟 实现打开文件夹的功能 (注意：一定要有 TrayIcon:: 前缀)
void TrayIcon::onOpenDirectoryTriggered()
{
    // 获取下载路径
    QString path = Settings::downloadDirectory();
    
    // 呼出系统资源管理器打开这个路径
    QDesktopServices::openUrl(QUrl::fromLocalFile(path));
}
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
