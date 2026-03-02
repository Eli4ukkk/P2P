#include <QDebug>
#include <QFileInfo>
#include <QJsonObject>
#include <QJsonDocument>
<<<<<<< HEAD
#include <QtConcurrent/QtConcurrentRun>

#include "transfermanager.h"
#include "settings.h"

TransferManager::TransferManager(QObject* parent)
    : QObject(parent),
      server_(new FileServer(this)),
      sender_(new FileSender(this))
{
    // 默认接收目录
    receiveDirPath_ = Settings::downloadDirectory();

    connect(server_, &FileServer::newConnectionFound,
            this,    &TransferManager::onIncomingConnection);

    connect(sender_, &FileSender::connectionSuccessful,
            this,    &TransferManager::onSendConnectionSuccessful);

    connect(sender_, &FileSender::connectionFailed,
            this,    &TransferManager::onSendConnectionFailed);

=======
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
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
    server_->start();
}

TransferManager::~TransferManager()
{
<<<<<<< HEAD
    // 清理所有未完成的接收 session
    for (auto& session : sessions_) {
        if (session.file) {
            if (session.file->isOpen()) session.file->close();
            delete session.file;
        }
=======
    if (receivingFile_) {
        if (receivingFile_->isOpen()) receivingFile_->close();
        delete receivingFile_;
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
    }
}

void TransferManager::setReceiveDirectory(const QString& dirPath)
{
    receiveDirPath_ = dirPath;
<<<<<<< HEAD
    QDir().mkpath(dirPath);
}

// =====================================================================
//   发送：将文件列表打包成 Bundle 后发起连接
// =====================================================================
void TransferManager::sendFiles(const QStringList& filePaths, const QHostAddress& destIp,
                                bool autoDelete)
{
    if (filePaths.isEmpty()) {
        qWarning() << "[TransferManager] 发送列表为空";
        return;
    }

    Bundle bundle;
    for (const QString& path : filePaths) {
        QFileInfo info(path);
        if (info.isDir()) {
            bundle.addDirectory(path);
        } else {
            bundle.addFile(path);
        }
    }
    sendBundle(bundle, destIp, autoDelete);
}

void TransferManager::sendBundle(const Bundle& bundle, const QHostAddress& destIp,
                                 bool autoDelete)
{
    if (bundle.isEmpty()) {
        qWarning() << "[TransferManager] Bundle 为空";
        return;
    }

    // 暂存，等连接成功后在 onSendConnectionSuccessful 中取出
    pendingItems_      = bundle.items();
    pendingAutoDelete_ = autoDelete;

    qDebug() << "[TransferManager] 准备发送" << pendingItems_.size() << "个文件 →" << destIp.toString();
    sender_->connectToDevice(destIp, Constants::TCP_PORT);
}

// =====================================================================
//   发送：连接成功，把实际发送工作扔到子线程
// =====================================================================
void TransferManager::onSendConnectionSuccessful(QTcpSocket* socket)
{
    QList<BundleItem> items      = pendingItems_;
    bool              autoDelete = pendingAutoDelete_;
    pendingItems_.clear();

    // 【关键】在子线程发送，主线程/UI 完全不阻塞
    // 注意：socket 已经在主线程创建，子线程只调用它的同步 write/waitForBytesWritten
    // 这在 Qt 中是允许的（只要不在多个线程同时访问同一 socket）
    QtConcurrent::run([this, socket, items, autoDelete]() {
        doSend(socket, items, autoDelete);
    });
}

void TransferManager::onSendConnectionFailed(const QString& errorMsg)
{
    qWarning() << "[TransferManager] 连接失败:" << errorMsg;
    // 通知 UI 发送失败
    emit transferError("(连接失败)", errorMsg);
    pendingItems_.clear();
}

// =====================================================================
//   doSend：在子线程里逐文件发送
// =====================================================================
void TransferManager::doSend(QTcpSocket* socket, const QList<BundleItem>& items, bool autoDelete)
{
    for (const BundleItem& item : items) {
        QFile file(item.absolutePath);
        if (!file.open(QIODevice::ReadOnly)) {
            qWarning() << "[Sender] 无法打开文件:" << item.absolutePath;
            // 用 QMetaObject::invokeMethod 跨线程安全地 emit 信号
            QMetaObject::invokeMethod(this, [this, item]() {
                emit transferError(item.relativePath, "无法打开文件");
            }, Qt::QueuedConnection);
            continue;
        }

        qint64 fileSize = item.size;

        // 通知 UI：开始传输（跨线程）
        QMetaObject::invokeMethod(this, [this, item, fileSize]() {
            emit transferStarted(item.relativePath, fileSize);
        }, Qt::QueuedConnection);

        // 1. 发 JSON 包头（携带相对路径，接收端可还原目录结构）
        QJsonObject json;
        json["filename"] = item.relativePath;
        json["size"]     = fileSize;
        Packet metaPacket(Packet::Json, QJsonDocument(json).toJson(QJsonDocument::Compact));
        if (!metaPacket.send(socket)) {
            qWarning() << "[Sender] 包头发送失败:" << item.relativePath;
            QMetaObject::invokeMethod(this, [this, item]() {
                emit transferError(item.relativePath, "网络中断");
            }, Qt::QueuedConnection);
            break;
        }

        // 2. 分块发 Binary
        qint64 totalSent = 0;
        bool   ok        = true;
        while (!file.atEnd()) {
            QByteArray chunk = file.read(Constants::CHUNK_SIZE);
            Packet dataPacket(Packet::Binary, chunk);
            if (!dataPacket.send(socket)) {
                ok = false;
                break;
            }
            totalSent += chunk.size();

            // 通知进度（跨线程）
            QMetaObject::invokeMethod(this, [this, item, totalSent, fileSize]() {
                emit transferProgress(item.relativePath, totalSent, fileSize);
            }, Qt::QueuedConnection);
        }
        file.close();

        if (!ok) {
            qWarning() << "[Sender] 数据发送中断:" << item.relativePath;
            QMetaObject::invokeMethod(this, [this, item]() {
                emit transferError(item.relativePath, "发送中断");
            }, Qt::QueuedConnection);
            break;
        }

        // 通知完成
        QMetaObject::invokeMethod(this, [this, item]() {
            emit transferFinished(item.relativePath);
        }, Qt::QueuedConnection);

        qDebug() << "[Sender] 文件发送完成:" << item.relativePath;

        if (autoDelete) QFile::remove(item.absolutePath);
    }

    // 全部发完，断开连接（在主线程中调用）
    QMetaObject::invokeMethod(socket, "disconnectFromHost", Qt::QueuedConnection);
}

// =====================================================================
//   接收：多并发，每个 socket 独立维护自己的 ReceiveSession
// =====================================================================
void TransferManager::onIncomingConnection(QTcpSocket* socket)
{
    qDebug() << "[Receiver] 新连接，来自:" << socket->peerAddress().toString();

    // 为这个 socket 创建一个空的 session
    sessions_[socket] = ReceiveSession{};

    connect(socket, &QTcpSocket::readyRead,
            this,   &TransferManager::onReceiverSocketReadyRead);

    // 【新增】连接断开时自动清理 session，防止内存泄漏
    connect(socket, &QTcpSocket::disconnected,
            this,   &TransferManager::onReceiverSocketDisconnected);
=======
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
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

void TransferManager::onReceiverSocketReadyRead()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) return;

    while (socket->bytesAvailable() > 0) {
        Packet* packet = Packet::read(socket);
<<<<<<< HEAD
        if (!packet) break;  // 数据不够，等下次 readyRead
        processReceivedPacket(packet, socket);
        delete packet;
    }
}

void TransferManager::onReceiverSocketDisconnected()
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    if (!socket) return;

    // 如果 session 里还有未完成的文件（对方异常断开），清理掉
    if (sessions_.contains(socket)) {
        ReceiveSession& session = sessions_[socket];
        if (session.file) {
            if (session.file->isOpen()) session.file->close();
            // 删除不完整的文件
            QFile::remove(receiveDirPath_ + "/" + session.filename);
            delete session.file;
            session.file = nullptr;
            qWarning() << "[Receiver] 对方断开，已删除不完整文件:" << session.filename;
        }
        sessions_.remove(socket);
    }

    socket->deleteLater();
}

void TransferManager::processReceivedPacket(Packet* packet, QTcpSocket* socket)
{
    ReceiveSession& session = sessions_[socket];

    switch (packet->type()) {

    case Packet::Json: {
        QJsonDocument doc  = QJsonDocument::fromJson(packet->content());
        QJsonObject   obj  = doc.object();
        QString filename   = obj["filename"].toString();
        qint64  fileSize   = obj["size"].toVariant().toLongLong();

        // 如果有上一个未关闭的文件（正常不该发生），清理掉
        if (session.file) {
            if (session.file->isOpen()) session.file->close();
            delete session.file;
            session.file = nullptr;
        }

        // 【改】支持相对路径（还原子目录结构）
        QString savePath = receiveDirPath_ + "/" + filename;
        QFileInfo info(savePath);
        QDir().mkpath(info.absolutePath());  // 确保子目录存在

        session.file     = new QFile(savePath);
        session.filename = filename;
        session.expected = fileSize;
        session.received = 0;

        if (!session.file->open(QIODevice::WriteOnly)) {
            qWarning() << "[Receiver] 无法创建文件:" << savePath;
            delete session.file;
            session.file = nullptr;
            socket->disconnectFromHost();
            return;
        }

        emit transferStarted(filename, fileSize);
        qDebug() << "[Receiver] 开始接收:" << filename << "(" << fileSize << "bytes)";
        break;
    }

    case Packet::Binary: {
        if (!session.file || !session.file->isOpen()) return;

        qint64 written   = session.file->write(packet->content());
        session.received += written;

        emit transferProgress(session.filename, session.received, session.expected);

        if (session.received >= session.expected) {
            session.file->close();
            delete session.file;
            session.file = nullptr;

            emit transferFinished(session.filename);
            qDebug() << "[Receiver] 接收完成:" << session.filename;
        }
        break;
    }

=======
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
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
    default:
        break;
    }
}
