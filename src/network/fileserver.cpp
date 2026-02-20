#include <QDebug>
#include <QHostAddress>
#include <QTcpSocket>
#include <QNetworkProxy> // 🌟 1. 加上这个头文件

#include "fileserver.h"

FileServer::FileServer(QObject *parent)
    : QObject(parent),
    tcpserver_(new QTcpServer(this))
{
    // 🌟 2. 加上这行代码：服务端也拒绝代理
    tcpserver_->setProxy(QNetworkProxy::NoProxy);
    
    connect(tcpserver_, &QTcpServer::newConnection, this, &FileServer::solveNewConnection); //
}

FileServer::~FileServer()
{
    this -> stop();
}

void FileServer::start()
{
    if(!tcpserver_ -> listen(QHostAddress::AnyIPv4, Constants::TCP_PORT))
    {   
        qDebug() << "listen失败！";
        return;
    }
    qDebug() << "listen成功！";
}

void FileServer::stop()
{
    tcpserver_ -> close();
}

void FileServer::solveNewConnection()
{   
    while(tcpserver_ -> hasPendingConnections())
    {
        QTcpSocket* tcpsocket = tcpserver_ -> nextPendingConnection();
        QHostAddress ip = tcpsocket -> peerAddress();
        quint16 tcpPort = tcpsocket -> peerPort();
        //qDebug() << "newConnectioniFound: ip:" << ip.toString() << ", tcpPort: "  << tcpPort;
        emit newConnectionFound(tcpsocket);
    }
}
