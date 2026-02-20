/* 
处理devicediscovery发出的信号(uid, name, ip, tcpport)，并且发出可以连接的设备的信号。
提供了start()接口。传出信号newConnectionFound()。
transfermanager会用到它。

职责：处理DeviceDiscovery发出的信号，发出可连接设备信号。
 */
#ifndef FILE_SERVER_H
#define FILE_SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>

#include "constants.h"

class FileServer : public QObject
{
    Q_OBJECT
private:
    QTcpServer* tcpserver_;
    
public:
    FileServer(QObject *parent = nullptr);
    ~FileServer();
    void start();
    void stop();
signals:
    void newConnectionFound(QTcpSocket* tcpsocket);
private slots:
    void solveNewConnection();
public slots:

};

#endif //FILE_SERVER_H
