#include <QDebug>
<<<<<<< HEAD
#include <QHostInfo>
=======
#include <QUuid>
#include <QHostInfo>
#include <QHostAddress>
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
#include <QJsonObject>
#include <QJsonDocument>
#include <QNetworkInterface>

#include "constants.h"
#include "devicediscovery.h"

<<<<<<< HEAD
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
=======
DeviceDiscovery::DeviceDiscovery(QObject *parent) : QObject(parent)
{
    udpsocket_ = new QUdpSocket(this);
    timer_ = new QTimer(this);
    uid_ = QUuid::createUuid().toString();
    name_ = QHostInfo::localHostName();

    connect(timer_, &QTimer::timeout, this, &DeviceDiscovery::sendBroadcast);
    connect(udpsocket_, &QUdpSocket::readyRead, this, &DeviceDiscovery::solveDatagram);
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

DeviceDiscovery::~DeviceDiscovery()
{
<<<<<<< HEAD
    stop();
=======
    this -> stop();
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

void DeviceDiscovery::start()
{
<<<<<<< HEAD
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
=======
    if(!udpsocket_ -> bind(QHostAddress::AnyIPv4, Constants::UDP_PORT, QUdpSocket::ShareAddress|QUdpSocket::ReuseAddressHint))
    {
        qDebug() << "[devicediscovery]bind失败！";
        return;
    }

    qDebug() << "[devicediscovery]广播中...";
    sendBroadcast();
    timer_ -> start(5000);
    qDebug() << "[devicediscovery]My:" << uid_;
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

void DeviceDiscovery::stop()
{
<<<<<<< HEAD
    broadcastTimer_->stop();
    timeoutTimer_->stop();
    udpSocket_->close();
=======
    timer_ -> stop();
    udpsocket_ -> close();
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

void DeviceDiscovery::sendBroadcast()
{
<<<<<<< HEAD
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
=======
    QJsonObject json;
    json["uid"] = uid_;
    json["name"] = name_;
    json["port"] = Constants::TCP_PORT;
    #ifdef Q_OS_WIN
        json["os"] = "windows";
    #else
        json["os"] = "linux";
    #endif
    QByteArray data = QJsonDocument(json).toJson(QJsonDocument::Compact);
    //遍历网卡（包括虚拟网卡）
    for(auto interface : QNetworkInterface::allInterfaces())
    {
        for(auto entry : interface.addressEntries())
        {
            if(
                entry.ip().isLoopback() ||
                entry.ip().protocol() != QAbstractSocket::IPv4Protocol ||
                entry.broadcast().isNull()
            ){
                continue;
            }
            udpsocket_ -> writeDatagram(data, entry.broadcast(), Constants::UDP_PORT);
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
        }
    }
}

<<<<<<< HEAD
QMap<QString, QString> DeviceDiscovery::getOnlineDevices() const
{
    return deviceNames_;
}

QHostAddress DeviceDiscovery::getDeviceIp(const QString& uid) const
{
=======
// 🌟 新增两个 getter 函数实现
QMap<QString, QString> DeviceDiscovery::getOnlineDevices() const {
    return deviceNames_;
}

QHostAddress DeviceDiscovery::getDeviceIp(const QString& uid) const {
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
    return onlineDevices_.value(uid, QHostAddress::Null);
}

void DeviceDiscovery::solveDatagram()
<<<<<<< HEAD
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
=======
{   
    while(udpsocket_ -> hasPendingDatagrams())
    {
        QByteArray data;
        data.resize(udpsocket_ -> pendingDatagramSize());
        QHostAddress senderip;
        quint16 senderPort;
        udpsocket_ ->readDatagram(data.data(), data.size(), &senderip, &senderPort);
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if(!doc.isObject())
        {   
            continue;
        }
        QJsonObject json = doc.object();
        QString remoteuid = json["uid"].toString();
        if(remoteuid == uid_ || remoteuid.isEmpty())
        {
            //qDebug() << "[devicediscovery]uid不符";
            continue;
        }
        qDebug() << "[devicediscovery]uid符合:" << remoteuid;
        QString name = json["name"].toString();
        int tcpPort = json["port"].toInt();
        if(tcpPort > 0)
        {
            // 🌟 核心修改：检查这个人是不是已经在通讯录里了
            if (!onlineDevices_.contains(remoteuid)) {
                // 如果是新朋友，记录下来
                onlineDevices_[remoteuid] = senderip;
                deviceNames_[remoteuid] = name;
                
                qDebug() << "👋 发现新设备上线:" << name << senderip;
                
                // 通知 GUI 更新菜单
                emit deviceListUpdated();
            } else {
                // 如果是老朋友，更新一下 IP (防止对方 IP 变了)
                if (onlineDevices_[remoteuid] != senderip) {
                    onlineDevices_[remoteuid] = senderip;
                }
                // 这里可以加一个“心跳机制”，记录最后一次看到他的时间
            }
            emit deviceFound(remoteuid, name, senderip, static_cast<quint16>(tcpPort));
        }
    }
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}
