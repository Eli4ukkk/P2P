#include <QDebug>
<<<<<<< HEAD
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
=======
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
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

FileServer::~FileServer()
{
<<<<<<< HEAD
    stop();
=======
    this -> stop();
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

void FileServer::start()
{
<<<<<<< HEAD
    if (!tcpServer_->listen(QHostAddress::AnyIPv4, Constants::TCP_PORT)) {
        qDebug() << "[FileServer] TCP 端口监听失败！端口:" << Constants::TCP_PORT;
        return;
    }
    qDebug() << "[FileServer] 已在端口" << Constants::TCP_PORT << "上监听";
=======
    if(!tcpserver_ -> listen(QHostAddress::AnyIPv4, Constants::TCP_PORT))
    {   
        qDebug() << "listen失败！";
        return;
    }
    qDebug() << "listen成功！";
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

void FileServer::stop()
{
<<<<<<< HEAD
    tcpServer_->close();
}

void FileServer::solveNewConnection()
{
    while (tcpServer_->hasPendingConnections()) {
        QTcpSocket* socket = tcpServer_->nextPendingConnection();
        emit newConnectionFound(socket);
=======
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
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
    }
}
