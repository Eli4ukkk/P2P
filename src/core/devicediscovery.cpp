#include <QDebug>
#include <QHostInfo>
#include <QJsonObject>
#include <QJsonDocument>
#include <QNetworkInterface>

#include "constants.h"
#include "devicediscovery.h"

DeviceDiscovery::DeviceDiscovery(QObject* parent)
    : QObject(parent),
      udpSocket_(new QUdpSocket(this)),
      broadcastTimer_(new QTimer(this)),
      timeoutTimer_(new QTimer(this)),
      uid_(Settings::deviceUUID()),       // 【改】从 Settings 读取持久化 UUID，不再每次生成新的
      name_(Settings::deviceName())
{
    connect(broadcastTimer_, &QTimer::timeout, this, &DeviceDiscovery::sendBroadcast);
    connect(udpSocket_,      &QUdpSocket::readyRead, this, &DeviceDiscovery::solveDatagram);
    connect(timeoutTimer_,   &QTimer::timeout, this, &DeviceDiscovery::checkTimeouts);
}

DeviceDiscovery::~DeviceDiscovery()
{
    stop();
}

void DeviceDiscovery::start()
{
    if (!udpSocket_->bind(QHostAddress::AnyIPv4, Constants::UDP_PORT,
                          QUdpSocket::ShareAddress | QUdpSocket::ReuseAddressHint)) {
        qWarning() << "[DeviceDiscovery] UDP bind 失败!";
        return;
    }

    sendBroadcast();
    broadcastTimer_->start(Constants::BROADCAST_INTERVAL_MS);

    // 【新增】每 5s 扫描一次，看谁超时了
    timeoutTimer_->start(Constants::BROADCAST_INTERVAL_MS);

    qDebug() << "[DeviceDiscovery] 已启动，本机 UUID:" << uid_;
}

void DeviceDiscovery::stop()
{
    broadcastTimer_->stop();
    timeoutTimer_->stop();
    udpSocket_->close();
}

void DeviceDiscovery::sendBroadcast()
{
    // 每次广播时刷新设备名（用户可能在设置里改过名字）
    name_ = Settings::deviceName();

    QJsonObject json;
    json["uid"]  = uid_;
    json["name"] = name_;
    json["port"] = Constants::TCP_PORT;
#ifdef Q_OS_WIN
    json["os"] = "windows";
#else
    json["os"] = "linux";
#endif

    QByteArray data = QJsonDocument(json).toJson(QJsonDocument::Compact);

    for (const auto& iface : QNetworkInterface::allInterfaces()) {
        for (const auto& entry : iface.addressEntries()) {
            if (entry.ip().isLoopback()
                || entry.ip().protocol() != QAbstractSocket::IPv4Protocol
                || entry.broadcast().isNull()) {
                continue;
            }
            udpSocket_->writeDatagram(data, entry.broadcast(), Constants::UDP_PORT);
        }
    }
}

QMap<QString, QString> DeviceDiscovery::getOnlineDevices() const
{
    return deviceNames_;
}

QHostAddress DeviceDiscovery::getDeviceIp(const QString& uid) const
{
    return onlineDevices_.value(uid, QHostAddress::Null);
}

void DeviceDiscovery::solveDatagram()
{
    while (udpSocket_->hasPendingDatagrams()) {
        QByteArray data;
        data.resize(static_cast<int>(udpSocket_->pendingDatagramSize()));
        QHostAddress senderIp;
        quint16 senderPort;
        udpSocket_->readDatagram(data.data(), data.size(), &senderIp, &senderPort);

        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (!doc.isObject()) continue;

        QJsonObject json     = doc.object();
        QString remoteUid    = json["uid"].toString();
        QString remoteName   = json["name"].toString();
        int     tcpPort      = json["port"].toInt();

        // 过滤自己的广播
        if (remoteUid.isEmpty() || remoteUid == uid_) continue;
        if (tcpPort <= 0) continue;

        bool isNew = !onlineDevices_.contains(remoteUid);

        // 更新通讯录和心跳时间
        onlineDevices_[remoteUid] = senderIp;
        deviceNames_[remoteUid]   = remoteName;
        lastSeen_[remoteUid]      = QDateTime::currentDateTime();  // 【新增】记录心跳

        if (isNew) {
            qDebug() << "[DeviceDiscovery] 新设备上线:" << remoteName << senderIp.toString();
            emit deviceListUpdated();
        }

        emit deviceFound(remoteUid, remoteName, senderIp, static_cast<quint16>(tcpPort));
    }
}

// 【新增】离线检测：遍历所有在线设备，超时的踢出去
void DeviceDiscovery::checkTimeouts()
{
    QDateTime now = QDateTime::currentDateTime();
    QList<QString> timedOut;

    for (auto it = lastSeen_.begin(); it != lastSeen_.end(); ++it) {
        if (it.value().msecsTo(now) > Constants::DEVICE_TIMEOUT_MS) {
            timedOut.append(it.key());
        }
    }

    for (const QString& uid : timedOut) {
        QString name = deviceNames_.value(uid, uid);
        qDebug() << "[DeviceDiscovery] 设备离线:" << name;
        onlineDevices_.remove(uid);
        deviceNames_.remove(uid);
        lastSeen_.remove(uid);
        emit deviceListUpdated();
    }
}
