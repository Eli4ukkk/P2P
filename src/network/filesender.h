/* 
处理FileServer的信号，连接信号中的设备。
提供connectToDevice(ip, tcpport)接口。
transfermanager中集成。

职责：负责接收服务端的信号，处理连接上设备。
*/
#ifndef FILE_SENDER_H
#define FILE_SENDER_H

#include <QObject>
#include <QTcpSocket>
#include <QHostAddress>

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