#include <QDataStream>
#include <QDebug>

#include "constants.h"
#include "packet.h"

Packet::Packet(PacketType type, const QByteArray& content)
    : type_(type), content_(content)
{}

bool Packet::send(QTcpSocket* socket) const
{
    if (!socket || !socket->isOpen()) return false;

    QByteArray block;
    QDataStream out(&block, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_5_0);

    out << QByteArray(Constants::PROTOCOL_NAME);
    out << static_cast<qint32>(Constants::PROTOCOL_VERSION);
    out << static_cast<qint32>(type_);
    out << content_;

    qint64 written = socket->write(block);
    if (written != block.size()) {
        qWarning() << "[Packet] write 不完整:" << written << "/" << block.size();
        return false;
    }
    // 【改】只在发大块数据时才阻塞等待，减少空等
    return socket->waitForBytesWritten(3000);
}

Packet* Packet::read(QTcpSocket* socket)
{
    if (!socket || !socket->isOpen()) return nullptr;

    QDataStream in(socket);
    in.setVersion(QDataStream::Qt_5_0);

    // startTransaction：数据不够时自动回滚读取位置，解决 TCP 粘包/半包
    in.startTransaction();

    QByteArray magicWord;
    qint32     version;
    qint32     typeInt;
    QByteArray content;
    in >> magicWord >> version >> typeInt >> content;

    if (!in.commitTransaction()) {
        // 数据还没到齐，等下次 readyRead
        return nullptr;
    }

    if (magicWord != QByteArray(Constants::PROTOCOL_NAME)) {
        qWarning() << "[Packet] 魔数不匹配，断开连接";
        socket->disconnectFromHost();
        return nullptr;
    }
    if (version != static_cast<qint32>(Constants::PROTOCOL_VERSION)) {
        qWarning() << "[Packet] 协议版本不兼容，断开连接";
        socket->disconnectFromHost();
        return nullptr;
    }

    return new Packet(static_cast<PacketType>(typeInt), content);
}
