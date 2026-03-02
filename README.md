# P2P 🚀

> 基于 Qt5 的局域网 P2P 文件传输工具，无需服务器，开箱即用。

---

## 功能特性

- 📡 自动发现局域网内的设备（UDP 广播）
- 📂 支持发送文件与文件夹
- 📊 实时传输进度显示
- 🔔 系统托盘常驻，不打扰工作
- 💾 自定义接收目录
- ✏️ 支持修改设备名称

---

## 项目结构

```
P2P/
├── resources/         # 图标等静态资源
└── src/
    ├── common/        # 公共常量（constants.h）
    ├── core/          # 核心业务层
    │   ├── devicediscovery  # 设备发现
    │   ├── transfermanager  # 传输调度
    │   └── settings         # 持久化配置
    ├── gui/           # 界面层
    │   ├── trayicon         # 系统托盘
    │   ├── transferwindow   # 传输进度窗口
    │   └── settingsdialog   # 设置对话框
    ├── network/       # 网络层
    │   ├── fileserver       # TCP 服务端（被动接收）
    │   └── filesender       # TCP 客户端（主动发送）
    └── protocol/      # 协议层
        ├── packet           # 数据包打包/拆包
        └── bundle           # 文件清单封装
```

---

## 协议格式

每个数据包的结构如下：

```
┌──────────┬──────────┬──────────┬──────────────┐
│ 魔数PIMP │  版本号  │   类型   │     内容     │
│  4字节   │  int32   │  int32   │  QByteArray  │
└──────────┴──────────┴──────────┴──────────────┘
```

- **Json 包**：传输文件元信息（文件名、大小）
- **Binary 包**：传输文件数据（每块 64KB）

---

## 完整信号与槽流转

### 程序启动

```
程序启动
│
├── DeviceDiscovery::start()
│       ├── udpSocket->bind()
│       └── timer->start(5000)
│
├── FileServer::start()
│       └── tcpServer->listen(AnyIPv4, 12345)
│
└── TrayIcon::show()
        └── trayIcon->show()
```

---

### 设备发现链路

```
QTimer::timeout（每5秒）
        └──→ DeviceDiscovery::sendBroadcast()
                    └── 遍历所有网卡
                    └── udpSocket->writeDatagram({uid, name, port}, broadcast, UDP_PORT)

本机收到对方广播
QUdpSocket::readyRead
        └──→ DeviceDiscovery::solveDatagram()
                    ├── 新设备 → 存入 onlineDevices_ / deviceNames_
                    │           ├── emit deviceFound(uid, name, ip, port)  [预留未用]
                    │           └── emit deviceListUpdated()
                    │                       └──→ TrayIcon::updateDeviceMenu()
                    │                                   └── 遍历 discovery_->getOnlineDevices()
                    │                                   └── 每个设备生成一个 QAction 加入 sendMenu_
                    │                                   └── connect(action::triggered → onSendToDeviceTriggered)
                    │
                    └── 已知设备 → 更新 ip（静默处理）
```

---

### 发送链路

```
用户右键托盘 → 点击设备名
QAction::triggered
        └──→ TrayIcon::onSendToDeviceTriggered()
                    ├── action->data() 取出 uid
                    ├── discovery_->getDeviceIp(uid) 查通讯录拿到 ip
                    ├── QFileDialog 弹出文件选择框
                    └── transfer_->sendFiles(files, targetIp)
                                └── sendingFilesQueue_ = files
                                └── sender_->connectToDevice(ip, 12345)
                                            └── tcpSocket->connectToHost(ip, 12345)
                                                        │
                                            ┌───────────┴───────────┐
                                         连接成功               连接失败
                                            │                       │
                               QTcpSocket::connected    QTcpSocket::errorOccurred
                                            │                       │
                                └──→ FileSender::onConnected()      │
                                            │           └──→ FileSender::onError()
                                            │                       └── emit connectionFailed(msg) [预留未用]
                                            │
                                └── emit connectionSuccessful(socket)
                                            │
                                └──→ TransferManager::onOutgoingConnectionSuccessful(socket)
                                            │
                                            └── 遍历 sendingFilesQueue_，每个文件：
                                                    │
                                                    ├── emit transferStarted(filename, fileSize)
                                                    │           └──→ TransferWindow::showTransferStarted()
                                                    │                           └── 弹出窗口，显示文件名和总大小
                                                    │
                                                    ├── Packet(Json, {filename, size}).send(socket)
                                                    │           └── 发包头（告诉对方文件名和大小）
                                                    │
                                                    ├── 循环读文件，每次 64KB：
                                                    │       ├── Packet(Binary, chunk).send(socket)
                                                    │       └── emit transferProgress(filename, sent, total)
                                                    │                   └──→ TransferWindow::updateProgress()
                                                    │                                   └── 更新进度条百分比
                                                    │
                                                    └── emit transferFinished(filename)
                                                                └──→ TransferWindow::showTransferFinished()
                                                                                └── 显示传输完成，进度条置 100%
```

---

### 接收链路

```
对方发来 TCP 连接请求
QTcpServer::newConnection
        └──→ FileServer::solveNewConnection()
                    └── tcpServer->nextPendingConnection() 拿到 socket
                    └── emit newConnectionFound(socket)
                                └──→ TransferManager::onIncomingConnection(socket)
                                            ├── connect(socket::readyRead    → onReceiverSocketReadyRead)
                                            └── connect(socket::disconnected → socket::deleteLater)

对方开始发数据
QTcpSocket::readyRead
        └──→ TransferManager::onReceiverSocketReadyRead()
                    └── 循环 Packet::read(socket)
                                │
                    ┌───────────┴───────────┐
               Json Packet             Binary Packet
                    │                       │
                    ├── 解析 filename/size   ├── receivingFile_->write(chunk)
                    ├── 创建本地文件         ├── currentSize_ += 写入字节数
                    └── emit transferStarted └── emit transferProgress(filename, current, expected)
                            └──→ TransferWindow          └──→ TransferWindow::updateProgress()
                            ::showTransferStarted()
                            └── 弹出窗口，显示文件名      └── currentSize_ >= expectedSize_？
                                                                    │
                                                         ┌──────────┴──────────┐
                                                        是                    否
                                                         │                （继续等待）
                                                   receivingFile_->close()
                                                   emit transferFinished(filename)
                                                         └──→ TransferWindow::showTransferFinished()
                                                                         └── 显示传输完成

                    └── 数据不完整 → commitTransaction 失败 → 返回 nullptr → 等下次 readyRead
```

---

### 托盘其他操作

```
QAction::triggered（打开文件夹）
        └──→ TrayIcon::onOpenDirectoryTriggered()
                    └── Settings::downloadDirectory() 获取路径
                    └── QDesktopServices::openUrl()   打开资源管理器

QAction::triggered（修改设备名）
        └──→ TrayIcon::onRenameDeviceTriggered()
                    ├── QInputDialog 弹出输入框
                    ├── Settings::setDeviceName(newName) 持久化保存
                    └── trayIcon->setToolTip() / showMessage() 更新提示

TransferManager::transferError(filename, msg)
        └──→ TrayIcon::onTransferError()
                    └── trayIcon->showMessage() 弹出错误气泡

QAction::triggered（退出）
        └──→ TrayIcon::onQuitTriggered()
                    └── QApplication::quit()
```

---

## 信号与槽汇总表

### DeviceDiscovery

| 信号 / 槽 | 类型 | 触发方 | 接收方 |
|-----------|------|--------|--------|
| `deviceFound(uid, name, ip, port)` | 信号 | 发现新设备 | 预留未用 |
| `deviceListUpdated()` | 信号 | 通讯录变化 | `TrayIcon::updateDeviceMenu()` |
| `sendBroadcast()` | 槽 | `QTimer::timeout` | — |
| `solveDatagram()` | 槽 | `QUdpSocket::readyRead` | — |

### FileServer

| 信号 / 槽 | 类型 | 触发方 | 接收方 |
|-----------|------|--------|--------|
| `newConnectionFound(socket)` | 信号 | 新 TCP 连接 | `TransferManager::onIncomingConnection()` |
| `solveNewConnection()` | 槽 | `QTcpServer::newConnection` | — |

### FileSender

| 信号 / 槽 | 类型 | 触发方 | 接收方 |
|-----------|------|--------|--------|
| `connectionSuccessful(socket)` | 信号 | 连接成功 | `TransferManager::onOutgoingConnectionSuccessful()` |
| `connectionFailed(errorMsg)` | 信号 | 连接失败 | 预留未用 |
| `onConnected()` | 槽 | `QTcpSocket::connected` | — |
| `onError(socketError)` | 槽 | `QTcpSocket::errorOccurred` | — |

### TransferManager

| 信号 / 槽 | 类型 | 触发方 | 接收方 |
|-----------|------|--------|--------|
| `transferStarted(filename, totalSize)` | 信号 | 开始传输 | `TransferWindow::showTransferStarted()` |
| `transferProgress(filename, bytes, total)` | 信号 | 每块数据 | `TransferWindow::updateProgress()` |
| `transferFinished(filename)` | 信号 | 传输完毕 | `TransferWindow::showTransferFinished()` |
| `transferError(filename, msg)` | 信号 | 传输出错 | `TrayIcon::onTransferError()` |
| `onIncomingConnection(socket)` | 槽 | `FileServer::newConnectionFound` | — |
| `onReceiverSocketReadyRead()` | 槽 | `QTcpSocket::readyRead` | — |
| `onOutgoingConnectionSuccessful(socket)` | 槽 | `FileSender::connectionSuccessful` | — |

### TrayIcon

| 槽 | 触发方 |
|----|--------|
| `updateDeviceMenu()` | `DeviceDiscovery::deviceListUpdated` |
| `onSendToDeviceTriggered()` | `QAction::triggered` |
| `onOpenDirectoryTriggered()` | `QAction::triggered` |
| `onRenameDeviceTriggered()` | `QAction::triggered` |
| `onTransferError(filename, msg)` | `TransferManager::transferError` |
| `onQuitTriggered()` | `QAction::triggered` |

### TransferWindow

| 槽 | 触发方 |
|----|--------|
| `showTransferStarted(filename, totalSize)` | `TransferManager::transferStarted` |
| `updateProgress(filename, bytes, total)` | `TransferManager::transferProgress` |
| `showTransferFinished(filename)` | `TransferManager::transferFinished` |

---

## 关键设计说明

| 设计 | 原因 |
|------|------|
| UDP 广播发现设备 | 无需服务器，纯 P2P |
| UUID 识别设备而非 IP | IP 可能变化，UUID 永久唯一 |
| JSON 包头 + Binary 包体 | 元数据与数据分离，协议清晰 |
| 64KB 分块传输 | 防止大文件阻塞，驱动进度条实时更新 |
| Bundle 扁平化清单 | 统一处理文件和文件夹，发送逻辑一致 |
| `setQuitOnLastWindowClosed(false)` | 关闭进度窗口不退出程序 |

---

## 构建方式

```bash
mkdir build && cd build
cmake .. -G "MinGW Makefiles"
mingw32-make
```

> 依赖：Qt5（Core / Network / Widgets）、CMake、MinGW