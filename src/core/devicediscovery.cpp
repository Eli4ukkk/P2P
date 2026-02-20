#include <QDebug>
#include <QUuid>
#include <QHostInfo>
#include <QHostAddress>
#include <QJsonObject>
#include <QJsonDocument>
#include <QNetworkInterface>

#include "constants.h"
#include "devicediscovery.h"

DeviceDiscovery::DeviceDiscovery(QObject *parent) : QObject(parent)
{
    udpsocket_ = new QUdpSocket(this);
    timer_ = new QTimer(this);
    uid_ = QUuid::createUuid().toString();
    name_ = QHostInfo::localHostName();

    connect(timer_, &QTimer::timeout, this, &DeviceDiscovery::sendBroadcast);
    connect(udpsocket_, &QUdpSocket::readyRead, this, &DeviceDiscovery::solveDatagram);
}

DeviceDiscovery::~DeviceDiscovery()
{
    this -> stop();
}

void DeviceDiscovery::start()
{
    if(!udpsocket_ -> bind(QHostAddress::AnyIPv4, Constants::UDP_PORT, QUdpSocket::ShareAddress|QUdpSocket::ReuseAddressHint))
    {
        qDebug() << "[devicediscovery]bind失败！";
        return;
    }

    qDebug() << "[devicediscovery]广播中...";
    sendBroadcast();
    timer_ -> start(5000);
    qDebug() << "[devicediscovery]My:" << uid_;
}

void DeviceDiscovery::stop()
{
    timer_ -> stop();
    udpsocket_ -> close();
}

void DeviceDiscovery::sendBroadcast()
{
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
        }
    }
}

// 🌟 新增两个 getter 函数实现
QMap<QString, QString> DeviceDiscovery::getOnlineDevices() const {
    return deviceNames_;
}

QHostAddress DeviceDiscovery::getDeviceIp(const QString& uid) const {
    return onlineDevices_.value(uid, QHostAddress::Null);
}

void DeviceDiscovery::solveDatagram()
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
}
