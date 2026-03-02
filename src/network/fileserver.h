<<<<<<< HEAD
=======
/* 
处理devicediscovery发出的信号(uid, name, ip, tcpport)，并且发出可以连接的设备的信号。
提供了start()接口。传出信号newConnectionFound()。
transfermanager会用到它。

职责：处理DeviceDiscovery发出的信号，发出可连接设备信号。
 */
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
#ifndef FILE_SERVER_H
#define FILE_SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>

#include "constants.h"

<<<<<<< HEAD
/**
 * FileServer —— TCP 服务端监听模块
 *
 * 职责：
 *   - 在 Constants::TCP_PORT 上监听 TCP 连接
 *   - 每有新连接到来，发出 newConnectionFound(socket) 信号
 *   - 不负责任何业务逻辑，只负责"开门迎客"
 */
class FileServer : public QObject
{
    Q_OBJECT

public:
    explicit FileServer(QObject* parent = nullptr);
    ~FileServer();

    void start();
    void stop();

signals:
    void newConnectionFound(QTcpSocket* socket);

private slots:
    void solveNewConnection();

private:
    QTcpServer* tcpServer_;
};

#endif // FILE_SERVER_H
=======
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
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
