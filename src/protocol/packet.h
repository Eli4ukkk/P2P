/*
 * Packet：PIMP 协议的封包/拆包单元。
 *
 * 包结构（二进制，大端）：
 *   [魔数 "PIMP"][版本 int32][类型 int32][内容 QByteArray（带长度前缀）]
 *
 * 接口：
 *   send(socket)         — 同步发送，返回 false 表示失败
 *   read(socket)         — 尝试从 socket 读一个完整包，数据不足返回 nullptr（不阻塞）
 */
#ifndef PACKET_H
#define PACKET_H

#include <QTcpSocket>
#include <QByteArray>

class Packet
{
public:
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

private:
    PacketType type_;
    QByteArray content_;
};

#endif // PACKET_H
