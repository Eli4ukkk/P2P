#include <QDebug>
#include <QDataStream>
#include <QByteArray>

#include "constants.h"
#include "packet.h"

Packet::Packet(PacketType type, QByteArray content)
    : type_(type),
    content_(content)
{

}

Packet::~Packet()
{

}

Packet::PacketType Packet::type() const
{
    return type_;
}

QByteArray Packet::content() const
{
    return content_;
}

bool Packet::send(QTcpSocket* socket)
{   
    QByteArray block;
    QDataStream out(&block, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_5_0);
    out << QByteArray(Constants::PROTOCOL_NAME);
    out << static_cast<qint32>(Constants::PROTOCOL_VERSION);
    out << static_cast<qint32>(type_);
    out << content_;
    socket -> write(block);
    return socket -> waitForBytesWritten();
}

Packet* Packet::read(QTcpSocket* socket)
{
    if(!socket ||
        !socket -> isOpen()
    ){
        return nullptr;
    }
    QDataStream in(socket);
    in.setVersion(QDataStream::Qt_5_0);
    in.startTransaction();
    QByteArray magicWord;
    qint32 version;
    qint32 typeInt;
    QByteArray content;
    in >> magicWord >> version >> typeInt >> content;
    if(!in.commitTransaction())
    {
        return nullptr;
    }
    if(magicWord != QByteArray(Constants::PROTOCOL_NAME))
    {   
        qDebug() << "[packet]magicWord错误";
        socket -> disconnectFromHost();
        return nullptr;
    }
    if(version != static_cast<qint32>(Constants::PROTOCOL_VERSION))
    {   
        qDebug() << "[packet]version错误";
        socket -> disconnectFromHost();
        return nullptr;
    }
    return new Packet(static_cast<PacketType>(typeInt), content);
}
