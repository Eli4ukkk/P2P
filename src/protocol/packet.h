/* 
打包/拆包(传送/接收包)
提供send()，read()接口。
在transfermanager中集调用，但是微观来看是Packet调用自身函数传递自己(Packet)。

职责：将文件 打包/拆包 实现不同文件类型的统一传输。
 */
#ifndef PACKET_H
#define PACKET_H

#include <QObject>
#include <QTcpSocket>

class Packet
{
public:
    enum PacketType
    {
        Json = 0,
        Binary,
        SUCCESS,
        FAILURE
    };
    Packet(PacketType type, QByteArray content);
    ~Packet();
    PacketType type() const;
    QByteArray content() const;
    bool send(QTcpSocket* socket);
    static Packet* read(QTcpSocket* socket);
signals:

private slots:
    
public slots:

private:
    PacketType type_;
    QByteArray content_;
};

#endif //PACKET_H
