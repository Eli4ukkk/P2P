#include <QDebug>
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
}

FileSender::~FileSender()
{
    abortConnection();
}

void FileSender::connectToDevice(const QHostAddress &ip, quint16 port)
{
    if (tcpsocket_->state() != QAbstractSocket::UnconnectedState) {
        tcpsocket_->abort(); 
    }
    qDebug() << "🚀 正在向" << ip.toString() << ":" << port << "发起 TCP 连接请求...";
    tcpsocket_->connectToHost(ip, port);
}

void FileSender::abortConnection()
{
    if (tcpsocket_->isOpen()) {
        tcpsocket_->abort();
    }
}

void FileSender::onConnected()
{
    qDebug() << "✅ 成功连上对方大门！对方IP:" << tcpsocket_->peerAddress().toString();
    emit connectionSuccessful(tcpsocket_);
}

void FileSender::onError(QAbstractSocket::SocketError socketError)
{
    Q_UNUSED(socketError);
    QString errorMsg = tcpsocket_->errorString();
    qDebug() << "❌ 连接失败：" << errorMsg;
    emit connectionFailed(errorMsg);
}