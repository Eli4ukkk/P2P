#include <QDebug>
#include <QFileInfo>
#include <QJsonObject>
#include <QJsonDocument>
#include <QCoreApplication> // 🌟 QCoreApplication::applicationDirPath()

#include "transfermanager.h"

TransferManager::TransferManager(QObject *parent)
    : QObject(parent),
      server_(new FileServer(this)),
      sender_(new FileSender(this)),
      receivingFile_(nullptr),
      autoDeleteAfterSend_(false) // 默认不删除
{   
    // 🌟 manager中实现保存路径 避免main杂乱
    QString projectRoot = findProjectRoot();
    savedataDir = projectRoot + "/" + "savedata";
    QDir().mkpath(savedataDir);
    TransferManager::setReceiveDirectory(savedataDir);

    connect(server_, &FileServer::newConnectionFound, this, &TransferManager::onIncomingConnection);
    connect(sender_, &FileSender::connectionSuccessful, this, &TransferManager::onOutgoingConnectionSuccessful);
    server_->start();
}

TransferManager::~TransferManager()
{
    if (receivingFile_) {
        if (receivingFile_->isOpen()) receivingFile_->close();
        delete receivingFile_;
    }
}

void TransferManager::setReceiveDirectory(const QString& dirPath)
{
    receiveDirPath_ = dirPath;
    QDir dir(receiveDirPath_);
    if (!dir.exists()) dir.mkpath(".");
}
// 🌟 findProjectRoot
QString TransferManager::findProjectRoot()
{
    QString rootpath = QCoreApplication::applicationDirPath();
    QDir rootdir(rootpath);
    while(
        !rootdir.exists("savedata") &&
        rootdir.cdUp()
    ){}
    return rootdir.exists("savedata") ? rootdir.absolutePath() : rootpath;
}
// ==========================================
//   发送流程：批量发送队列中的文件
// ==========================================
void TransferManager::sendFiles(const QStringList& filePaths, const QHostAddress& destIp, bool autoDelete)
{
    if (filePaths.isEmpty()) {
        qDebug() << "⚠️ 发送中止：发送列表为空！";
        return;
    }
    
    // 把要发送的文件塞进队列，记录是否需要删除
    sendingFilesQueue_ = filePaths;
    autoDeleteAfterSend_ = autoDelete;
    
    qDebug() << "🚀 准备批量发送" << filePaths.size() << "个文件到 IP:" << destIp.toString();
    sender_->connectToDevice(destIp, Constants::TCP_PORT);
}

void TransferManager::onOutgoingConnectionSuccessful(QTcpSocket* socket)
{
    qDebug() << "✅ [Sender] 成功连上对方大门，开启疯狂发货模式！";
    
    for (const QString& filePath : sendingFilesQueue_) {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly)) continue;

        QFileInfo fileInfo(filePath);
        QString filename = fileInfo.fileName();
        qint64 fileSize = fileInfo.size();

        // 📢 触发信号：告诉进度条，我们要开始发啦！
        emit transferStarted(filename, fileSize);

        // 📦 1. 打 JSON 包头
        QJsonObject json;
        json["filename"] = filename;
        json["size"] = fileSize;
        Packet metadataPacket(Packet::Json, QJsonDocument(json).toJson(QJsonDocument::Compact));
        if (!metadataPacket.send(socket)) break;

        // 📦 2. 打 Binary 包体 (切块发送，驱动进度条)
        const qint64 CHUNK_SIZE = 64 * 1024; // 每次发 64KB
        qint64 totalSent = 0;

        while (!file.atEnd()) {
            QByteArray chunk = file.read(CHUNK_SIZE);
            Packet fileDataPacket(Packet::Binary, chunk);
            if (!fileDataPacket.send(socket)) break;
            
            totalSent += chunk.size();
            // 📢 触发信号：告诉进度条更新百分比！
            emit transferProgress(filename, totalSent, fileSize);
            
            QCoreApplication::processEvents(); // 防止界面卡死
        }
        file.close();

        // 📢 触发信号：告诉进度条，发完了！
        emit transferFinished(filename);
        qDebug() << "📤 [Sender] 成功发送文件:" << filename;

        if (autoDeleteAfterSend_) QFile::remove(filePath);
    }
    
    sendingFilesQueue_.clear();
    socket->disconnectFromHost();
}

// ==========================================
//   接收流程：无限接收，存入 savedata
// ==========================================
void TransferManager::onIncomingConnection(QTcpSocket* socket)
{
    qDebug() << "📥 [Receiver] 通道已建立，准备接收连环快递...";
    connect(socket, &QTcpSocket::readyRead, this, &TransferManager::onReceiverSocketReadyRead);
    connect(socket, &QTcpSocket::disconnected, socket, &QTcpSocket::deleteLater);
}

void TransferManager::onReceiverSocketReadyRead()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) return;

    while (socket->bytesAvailable() > 0) {
        Packet* packet = Packet::read(socket);
        if (packet) {
            processReceivedPacket(packet, socket);
            delete packet;
        } else {
            break;
        }
    }
} 

void TransferManager::processReceivedPacket(Packet* packet, QTcpSocket* socket)
{
    switch (packet->type()) {
    case Packet::Json: {
        QJsonDocument doc = QJsonDocument::fromJson(packet->content());
        currentRecvFilename_ = doc.object()["filename"].toString();
        expectedSize_ = doc.object()["size"].toVariant().toLongLong(); // 记录总大小
        currentSize_ = 0; // 收到的清零
        
        QString savePath = receiveDirPath_ + "/" + currentRecvFilename_;
        if (receivingFile_) { delete receivingFile_; }
        receivingFile_ = new QFile(savePath);
        if (!receivingFile_->open(QIODevice::WriteOnly)) {
             socket->disconnectFromHost();
             return;
        }
        
        // 📢 触发信号：告诉进度条，有人给我发文件啦！
        emit transferStarted(currentRecvFilename_, expectedSize_);
        break;
    }
    case Packet::Binary: {
        if (!receivingFile_ || !receivingFile_->isOpen()) return;
        
        qint64 bytesWritten = receivingFile_->write(packet->content());
        currentSize_ += bytesWritten;
        
        // 📢 触发信号：告诉进度条更新接收进度！
        emit transferProgress(currentRecvFilename_, currentSize_, expectedSize_);

        // 只有收满了，才关门！
        if (currentSize_ >= expectedSize_) {
            receivingFile_->close();
            delete receivingFile_; 
            receivingFile_ = nullptr; 
            
            // 📢 触发信号：告诉进度条，接收完毕！
            emit transferFinished(currentRecvFilename_);
            qDebug() << "  ✅ [Receiver] 该文件接收成功并已保存！";
        }
        break;
    }
    default:
        break;
    }
}
