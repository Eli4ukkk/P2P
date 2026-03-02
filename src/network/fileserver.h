#ifndef FILE_SERVER_H
#define FILE_SERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>

#include "constants.h"

/**
 * FileServer —— TCP 服务端监听模块
 *
 * 职责：
 *   - 在 Constants::TCP_PORT 上监听 TCP 连接
 *   - 每有新连接到来，发出 newConnectionFound(socket) 信号
 *   - 不负责任何业务逻辑，只负责"开门迎客"
 */
class FileServer : public QObject
{
    Q_OBJECT

public:
    explicit FileServer(QObject* parent = nullptr);
    ~FileServer();

    void start();
    void stop();

signals:
    void newConnectionFound(QTcpSocket* socket);

private slots:
    void solveNewConnection();

private:
    QTcpServer* tcpServer_;
};

#endif // FILE_SERVER_H
