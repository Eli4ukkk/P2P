/*
 * TransferManager：发送/接收的总调度中心。
 *
 * 【优化点】
 *  1. 发送改用 QtConcurrent::run 在子线程执行，主线程不再卡顿
 *  2. 接收支持多并发：用 QHash 按 socket 指针区分各自的接收状态
 *  3. 移除冗余的 findProjectRoot()，统一用 Settings::downloadDirectory()
 *  4. 新增 sendBundle(bundle, ip)，支持发送文件夹
 *  5. 新增 connectionFailed 信号，让 UI 能提示失败
 *
 * 信号：
 *   transferStarted(filename, totalSize)
 *   transferProgress(filename, bytesTransferred, totalSize)
 *   transferFinished(filename)
 *   transferError(filename, errorMsg)       【新增】
 */
#ifndef TRANSFER_MANAGER_H
#define TRANSFER_MANAGER_H

#include <QObject>
#include <QTcpSocket>
#include <QFile>
#include <QDir>
#include <QHostAddress>
#include <QStringList>
#include <QHash>

#include "fileserver.h"
#include "filesender.h"
#include "packet.h"
#include "bundle.h"

// 每个 socket 对应一个接收状态
struct ReceiveSession {
    QFile*  file        = nullptr;
    QString filename;
    qint64  expected    = 0;
    qint64  received    = 0;
};

class TransferManager : public QObject
{
    Q_OBJECT
public:
    explicit TransferManager(QObject* parent = nullptr);
    ~TransferManager();

    void setReceiveDirectory(const QString& dirPath);

    // 发送文件列表（在子线程执行，不阻塞 UI）
    void sendFiles(const QStringList& filePaths, const QHostAddress& destIp,
                   bool autoDelete = false);

    // 【新增】发送 Bundle（支持文件夹）
    void sendBundle(const Bundle& bundle, const QHostAddress& destIp,
                    bool autoDelete = false);

signals:
    void transferStarted(const QString& filename, qint64 totalSize);
    void transferProgress(const QString& filename, qint64 bytesTransferred, qint64 totalSize);
    void transferFinished(const QString& filename);
    void transferError(const QString& filename, const QString& errorMsg);  // 【新增】

private slots:
    void onIncomingConnection(QTcpSocket* socket);
    void onReceiverSocketReadyRead();
    void onReceiverSocketDisconnected();
    void onSendConnectionSuccessful(QTcpSocket* socket);
    void onSendConnectionFailed(const QString& errorMsg);

private:
    void processReceivedPacket(Packet* packet, QTcpSocket* socket);
    // 实际的发送逻辑（在子线程里运行）
    void doSend(QTcpSocket* socket, const QList<BundleItem>& items, bool autoDelete);

private:
    FileServer*  server_;
    FileSender*  sender_;

    QString receiveDirPath_;

    // 发送端暂存（等连接成功后用）
    QList<BundleItem> pendingItems_;
    bool              pendingAutoDelete_ = false;

    // 接收端：多连接并发，按 socket 指针区分状态
    QHash<QTcpSocket*, ReceiveSession> sessions_;
};

#endif // TRANSFER_MANAGER_H
