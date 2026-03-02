#include <QDebug>
#include <QNetworkProxy>

#include "fileserver.h"

FileServer::FileServer(QObject* parent)
    : QObject(parent),
      tcpServer_(new QTcpServer(this))
{
    // 明确拒绝代理，防止系统代理设置干扰局域网直连
    tcpServer_->setProxy(QNetworkProxy::NoProxy);

    connect(tcpServer_, &QTcpServer::newConnection,
            this,       &FileServer::solveNewConnection);
}

FileServer::~FileServer()
{
    stop();
}

void FileServer::start()
{
    if (!tcpServer_->listen(QHostAddress::AnyIPv4, Constants::TCP_PORT)) {
        qDebug() << "[FileServer] TCP 端口监听失败！端口:" << Constants::TCP_PORT;
        return;
    }
    qDebug() << "[FileServer] 已在端口" << Constants::TCP_PORT << "上监听";
}

void FileServer::stop()
{
    tcpServer_->close();
}

void FileServer::solveNewConnection()
{
    while (tcpServer_->hasPendingConnections()) {
        QTcpSocket* socket = tcpServer_->nextPendingConnection();
        emit newConnectionFound(socket);
    }
}
