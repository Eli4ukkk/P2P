<<<<<<< HEAD
/*
 * Packet：PIMP 协议的封包/拆包单元。
 *
 * 包结构（二进制，大端）：
 *   [魔数 "PIMP"][版本 int32][类型 int32][内容 QByteArray（带长度前缀）]
 *
 * 接口：
 *   send(socket)         — 同步发送，返回 false 表示失败
 *   read(socket)         — 尝试从 socket 读一个完整包，数据不足返回 nullptr（不阻塞）
=======
/* 
打包/拆包(传送/接收包)
提供send()，read()接口。
在transfermanager中集调用，但是微观来看是Packet调用自身函数传递自己(Packet)。

职责：将文件 打包/拆包 实现不同文件类型的统一传输。
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
 */
#ifndef PACKET_H
#define PACKET_H

<<<<<<< HEAD
#include <QTcpSocket>
#include <QByteArray>
=======
#include <QObject>
#include <QTcpSocket>
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1

class Packet
{
public:
<<<<<<< HEAD
    enum PacketType {
        Json    = 0,
        Binary  = 1,
        Success = 2,
        Failure = 3
    };

    Packet(PacketType type, const QByteArray& content);
    ~Packet() = default;

    bool send(QTcpSocket* socket) const;
    static Packet* read(QTcpSocket* socket);

    PacketType  type()    const { return type_;    }
    QByteArray  content() const { return content_; }
=======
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
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1

private:
    PacketType type_;
    QByteArray content_;
};

<<<<<<< HEAD
#endif // PACKET_H
=======
#endif //PACKET_H
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
