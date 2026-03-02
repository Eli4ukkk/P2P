<<<<<<< HEAD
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
=======
/* 
集成devicediscovery，fileserver，filesender，packet功能，将这几个骨架功能集成，进一步包装。找到savedata路径，设置路径(的方法（已经被优化）)。
setReceiveDirectory()，sendFiles()，findProjectRoot()。信号：transferStarted(filename, totalsize)，transferProgress(filename, bytesTransferred, totalSize)，transferFinished(filename)。
main(主程序)用它。

职责：集成骨架功能，将功能集包装，方便main的使用。找data的路径，设置路径（已经被优化）。
*/
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
#ifndef TRANSFER_MANAGER_H
#define TRANSFER_MANAGER_H

#include <QObject>
#include <QTcpSocket>
#include <QFile>
#include <QDir>
#include <QHostAddress>
<<<<<<< HEAD
#include <QStringList>
#include <QHash>
=======
#include <QStringList> // 🌟 新增：字符串列表
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1

#include "fileserver.h"
#include "filesender.h"
#include "packet.h"
<<<<<<< HEAD
#include "bundle.h"

// 每个 socket 对应一个接收状态
struct ReceiveSession {
    QFile*  file        = nullptr;
    QString filename;
    qint64  expected    = 0;
    qint64  received    = 0;
};
=======
#include "devicediscovery.h"
// #include "transferwindow.h"
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1

class TransferManager : public QObject
{
    Q_OBJECT
public:
<<<<<<< HEAD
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
=======
    explicit TransferManager(QObject *parent = nullptr);
    ~TransferManager();

    // 设置接收文件夹路径 (savedata)
    void setReceiveDirectory(const QString& dirPath);

    // 🌟 新增：批量发送多个文件，并提供“发送后删除”选项
    void sendFiles(const QStringList& filePaths, const QHostAddress& destIp, bool autoDelete = false);

    // 🌟 找根目录
    QString findProjectRoot();
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1

private slots:
    void onIncomingConnection(QTcpSocket* socket);
    void onReceiverSocketReadyRead();
<<<<<<< HEAD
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
=======
    void onOutgoingConnectionSuccessful(QTcpSocket* socket);
    
// 🌟 新增：加在这里！向外广播的信号
signals:
    void transferStarted(const QString& filename, qint64 totalSize);
    void transferProgress(const QString& filename, qint64 bytesTransferred, qint64 totalSize);
    void transferFinished(const QString& filename);

private:
    void processReceivedPacket(Packet* packet, QTcpSocket* socket);

private:
    FileServer* server_;
    FileSender* sender_;

    // --- 发送状态 ---
    QStringList sendingFilesQueue_; // 🌟 升级为：待发送文件队列
    bool autoDeleteAfterSend_;      // 🌟 是否阅后即焚

    // --- 接收状态 ---
    QString receiveDirPath_;  
    QFile* receivingFile_;
    QString savedataDir; //保存路径
    
    // 👇 补上这三个变量用来给进度条记账
    qint64 expectedSize_ = 0; 
    qint64 currentSize_ = 0;
    QString currentRecvFilename_;
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
};

#endif // TRANSFER_MANAGER_H
