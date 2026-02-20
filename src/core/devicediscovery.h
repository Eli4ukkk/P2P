/* 
解决了 发现/传出 设备的问题。
提供了start()接口。传出了信号deviceFound(uid, name, ip, tcpport)。
提供了getOnlineDevices()接口。
提供了getDeviceIp()。
transfermanager会用到它，trayicon也会用到它。

职责：DeviceCovery：负责发现局域网内的设备，传出局域网内的设备(uid, name, ip, tcpport)。 这些参数用于后续的发送接收文件。
 */
#ifndef DEVICE_DISCOVERY_H
#define DEVICE_DISCOVERY_H

#include <QObject>
#include <QUdpSocket>
#include <QTimer>
#include <QHostAddress>
#include <QMap> // 🌟 新增

#include "constants.h"

class DeviceDiscovery : public QObject
{
    Q_OBJECT
private:
    QUdpSocket* udpsocket_;
    QTimer* timer_;
    QString uid_;
    QString name_;

    // 🌟 新增：通讯录
    // Key: UID, Value: IP地址
    QMap<QString, QHostAddress> onlineDevices_; 
    // Key: UID, Value: 设备名字
    QMap<QString, QString> deviceNames_;
public:
    explicit DeviceDiscovery(QObject* parent = nullptr);
    ~DeviceDiscovery();
    void start();
    void stop();

    // 🌟 新增：获取当前所有在线设备列表 (UID -> 名字)
    QMap<QString, QString> getOnlineDevices() const;
    // 🌟 新增：通过 UID 获取 IP
    QHostAddress getDeviceIp(const QString& uid) const;
signals:
    void deviceFound(const QString &uid, const QString &name, const QHostAddress &ip, quint16 tcpPort);
    
    // 🌟 新信号：当设备列表发生变化时（有人上线/离线），通知 GUI 刷新菜单
    void deviceListUpdated();
private slots:
    void sendBroadcast();
    void solveDatagram();
public slots:
    
};

#endif //DEVICE_DISCOVERY_H