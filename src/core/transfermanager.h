/* 
集成devicediscovery，fileserver，filesender，packet功能，将这几个骨架功能集成，进一步包装。找到savedata路径，设置路径(的方法（已经被优化）)。
setReceiveDirectory()，sendFiles()，findProjectRoot()。信号：transferStarted(filename, totalsize)，transferProgress(filename, bytesTransferred, totalSize)，transferFinished(filename)。
main(主程序)用它。

职责：集成骨架功能，将功能集包装，方便main的使用。找data的路径，设置路径（已经被优化）。
*/
#ifndef TRANSFER_MANAGER_H
#define TRANSFER_MANAGER_H

#include <QObject>
#include <QTcpSocket>
#include <QFile>
#include <QDir>
#include <QHostAddress>
#include <QStringList> // 🌟 新增：字符串列表

#include "fileserver.h"
#include "filesender.h"
#include "packet.h"
#include "devicediscovery.h"
// #include "transferwindow.h"

class TransferManager : public QObject
{
    Q_OBJECT
public:
    explicit TransferManager(QObject *parent = nullptr);
    ~TransferManager();

    // 设置接收文件夹路径 (savedata)
    void setReceiveDirectory(const QString& dirPath);

    // 🌟 新增：批量发送多个文件，并提供“发送后删除”选项
    void sendFiles(const QStringList& filePaths, const QHostAddress& destIp, bool autoDelete = false);

    // 🌟 找根目录
    QString findProjectRoot();

private slots:
    void onIncomingConnection(QTcpSocket* socket);
    void onReceiverSocketReadyRead();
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
};

#endif // TRANSFER_MANAGER_H
