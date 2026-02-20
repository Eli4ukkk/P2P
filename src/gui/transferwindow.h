/* 
优化，提供窗口，进度条。
接口为构造函数TransferWindow()。
通过信号来激活功能(函数)。

调用Qt窗口库，提供窗口，进度条。
*/
#ifndef TRANSFERWINDOW_H
#define TRANSFERWINDOW_H

#include <QWidget>
#include <QProgressBar>
#include <QLabel>
#include <QVBoxLayout>

class TransferWindow : public QWidget
{
    Q_OBJECT
public:
    explicit TransferWindow(QWidget *parent = nullptr);

public slots:
    // 准备接收来自大管家的三个信号
    void showTransferStarted(const QString& filename, qint64 totalSize);
    void updateProgress(const QString& filename, qint64 bytesTransferred, qint64 totalSize);
    void showTransferFinished(const QString& filename);

private:
    QLabel* filenameLabel_;
    QProgressBar* progressBar_;
    QLabel* infoLabel_;
};

#endif // TRANSFERWINDOW_H