/*
 * DeviceDiscovery：负责局域网设备发现与离线检测。
 *
 * 【新增】离线检测：每个设备上次广播时间被记录，
 *         如果超过 DEVICE_TIMEOUT_MS 没收到心跳，自动判定离线。
 *
 * 对外接口：
 *   start() / stop()
 *   getOnlineDevices() → QMap<uid, name>
 *   getDeviceIp(uid)   → QHostAddress
 *
 * 信号：
 *   deviceFound(uid, name, ip, tcpPort)
 *   deviceListUpdated()          — 新设备上线/设备离线 都会触发
 */
#ifndef DEVICE_DISCOVERY_H
#define DEVICE_DISCOVERY_H

#include <QObject>
#include <QUdpSocket>
#include <QTimer>
#include <QHostAddress>
#include <QMap>
#include <QDateTime>

#include "constants.h"
#include "settings.h"

class DeviceDiscovery : public QObject
{
    Q_OBJECT
public:
    explicit DeviceDiscovery(QObject* parent = nullptr);
    ~DeviceDiscovery();

    void start();
    void stop();

    QMap<QString, QString> getOnlineDevices() const;
    QHostAddress getDeviceIp(const QString& uid) const;

signals:
    void deviceFound(const QString& uid, const QString& name,
                     const QHostAddress& ip, quint16 tcpPort);
    void deviceListUpdated();

private slots:
    void sendBroadcast();
    void solveDatagram();
    void checkTimeouts();   // 【新增】定时检查离线设备

private:
    QUdpSocket* udpSocket_;
    QTimer*     broadcastTimer_;
    QTimer*     timeoutTimer_;  // 【新增】离线检测定时器

    QString uid_;
    QString name_;

    QMap<QString, QHostAddress> onlineDevices_;
    QMap<QString, QString>      deviceNames_;
    QMap<QString, QDateTime>    lastSeen_;      // 【新增】每个设备最后一次心跳时间
};

#endif // DEVICE_DISCOVERY_H
