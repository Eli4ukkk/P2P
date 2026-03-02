<<<<<<< HEAD
=======
/* 
处理FileServer的信号，连接信号中的设备。
提供connectToDevice(ip, tcpport)接口。
transfermanager中集成。

职责：负责接收服务端的信号，处理连接上设备。
*/
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
#ifndef FILE_SENDER_H
#define FILE_SENDER_H

#include <QObject>
#include <QTcpSocket>
#include <QHostAddress>

<<<<<<< HEAD
/**
 * FileSender —— TCP 客户端连接模块
 *
 * 职责：
 *   - 主动发起 TCP 连接
 *   - 连接成功：发出 connectionSuccessful(socket) 信号
 *   - 连接失败：发出 connectionFailed(errorMsg) 信号
 *   - 不负责数据发送，只负责"建立通道"
 */
class FileSender : public QObject
{
    Q_OBJECT

public:
    explicit FileSender(QObject* parent = nullptr);
    ~FileSender();

    void connectToDevice(const QHostAddress& ip, quint16 port);
    void abortConnection();

signals:
    void connectionSuccessful(QTcpSocket* socket);
    void connectionFailed(const QString& errorMsg);

private slots:
    void onConnected();
    void onError(QAbstractSocket::SocketError socketError);

private:
    QTcpSocket* tcpSocket_;
};

#endif // FILE_SENDER_H
=======
class FileSender : public QObject
{
    Q_OBJECT
public:
    explicit FileSender(QObject *parent = nullptr);
    ~FileSender();
    void connectToDevice(const QHostAddress &ip, quint16 port);
    void abortConnection();
signals:
    void connectionSuccessful(QTcpSocket* socket);
    void connectionFailed(const QString &errorMsg);
private slots:
    void onConnected();
    void onError(QAbstractSocket::SocketError socketError);
private:
    QTcpSocket* tcpsocket_;
};

#endif // FILE_SENDER_H
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
