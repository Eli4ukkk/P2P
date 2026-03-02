#include <QDebug>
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
}

FileSender::~FileSender()
{
    abortConnection();
}

void FileSender::connectToDevice(const QHostAddress& ip, quint16 port)
{
    if (tcpSocket_->state() != QAbstractSocket::UnconnectedState) {
        tcpSocket_->abort();
    }
    qDebug() << "[FileSender] 正在连接" << ip.toString() << ":" << port;
    tcpSocket_->connectToHost(ip, port);
}

void FileSender::abortConnection()
{
    if (tcpSocket_->isOpen()) {
        tcpSocket_->abort(); // abort 而非 close：立即断开，不等待缓冲区
    }
}

void FileSender::onConnected()
{
    qDebug() << "[FileSender] 连接成功:" << tcpSocket_->peerAddress().toString();
    emit connectionSuccessful(tcpSocket_);
}

void FileSender::onError(QAbstractSocket::SocketError socketError)
{
    Q_UNUSED(socketError);
    qDebug() << "[FileSender] 连接失败:" << tcpSocket_->errorString();
    emit connectionFailed(tcpSocket_->errorString());
}
