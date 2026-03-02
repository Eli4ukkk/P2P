#include <QDebug>
<<<<<<< HEAD
#include <QNetworkProxy>

#include "filesender.h"

FileSender::FileSender(QObject* parent)
    : QObject(parent),
      tcpSocket_(new QTcpSocket(this))
{
    tcpSocket_->setProxy(QNetworkProxy::NoProxy);

    connect(tcpSocket_, &QTcpSocket::connected,
            this,       &FileSender::onConnected);
    connect(tcpSocket_, &QTcpSocket::errorOccurred,
            this,       &FileSender::onError);
=======
#include <QNetworkProxy> // 🌟 1. 加上这个头文件

#include "filesender.h"

FileSender::FileSender(QObject *parent)
    : QObject(parent),
      tcpsocket_(new QTcpSocket(this))
{
    // 🌟 2. 加上这行核心代码：绝对不使用任何代理，强制局域网直连！
    tcpsocket_->setProxy(QNetworkProxy::NoProxy);

    connect(tcpsocket_, &QTcpSocket::connected, this, &FileSender::onConnected);
#if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
    connect(tcpsocket_, &QTcpSocket::errorOccurred, this, &FileSender::onError);
#else
    connect(tcpsocket_, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::error), this, &FileSender::onError);
#endif
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

FileSender::~FileSender()
{
    abortConnection();
}

<<<<<<< HEAD
void FileSender::connectToDevice(const QHostAddress& ip, quint16 port)
{
    if (tcpSocket_->state() != QAbstractSocket::UnconnectedState) {
        tcpSocket_->abort();
    }
    qDebug() << "[FileSender] 正在连接" << ip.toString() << ":" << port;
    tcpSocket_->connectToHost(ip, port);
=======
void FileSender::connectToDevice(const QHostAddress &ip, quint16 port)
{
    if (tcpsocket_->state() != QAbstractSocket::UnconnectedState) {
        tcpsocket_->abort(); 
    }
    qDebug() << "🚀 正在向" << ip.toString() << ":" << port << "发起 TCP 连接请求...";
    tcpsocket_->connectToHost(ip, port);
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

void FileSender::abortConnection()
{
<<<<<<< HEAD
    if (tcpSocket_->isOpen()) {
        tcpSocket_->abort(); // abort 而非 close：立即断开，不等待缓冲区
=======
    if (tcpsocket_->isOpen()) {
        tcpsocket_->abort();
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
    }
}

void FileSender::onConnected()
{
<<<<<<< HEAD
    qDebug() << "[FileSender] 连接成功:" << tcpSocket_->peerAddress().toString();
    emit connectionSuccessful(tcpSocket_);
=======
    qDebug() << "✅ 成功连上对方大门！对方IP:" << tcpsocket_->peerAddress().toString();
    emit connectionSuccessful(tcpsocket_);
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

void FileSender::onError(QAbstractSocket::SocketError socketError)
{
    Q_UNUSED(socketError);
<<<<<<< HEAD
    qDebug() << "[FileSender] 连接失败:" << tcpSocket_->errorString();
    emit connectionFailed(tcpSocket_->errorString());
}
=======
    QString errorMsg = tcpsocket_->errorString();
    qDebug() << "❌ 连接失败：" << errorMsg;
    emit connectionFailed(errorMsg);
}
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
