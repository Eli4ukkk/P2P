<<<<<<< HEAD
/*
 * TransferWindow：传输进度窗口。
 *
 * 【优化】
 *  - 支持同时显示多个传输任务（用 QListWidget 列表替代单行 Label）
 *  - 新增错误提示（红色行）
 *  - 传输完成 3s 后自动关闭窗口（可选）
 */
=======
/* 
优化，提供窗口，进度条。
接口为构造函数TransferWindow()。
通过信号来激活功能(函数)。

调用Qt窗口库，提供窗口，进度条。
*/
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
#ifndef TRANSFERWINDOW_H
#define TRANSFERWINDOW_H

#include <QWidget>
#include <QProgressBar>
#include <QLabel>
#include <QVBoxLayout>
<<<<<<< HEAD
#include <QListWidget>
#include <QTimer>
#include <QHash>
=======
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1

class TransferWindow : public QWidget
{
    Q_OBJECT
public:
<<<<<<< HEAD
    explicit TransferWindow(QWidget* parent = nullptr);

public slots:
    void showTransferStarted(const QString& filename, qint64 totalSize);
    void updateProgress(const QString& filename, qint64 bytesTransferred, qint64 totalSize);
    void showTransferFinished(const QString& filename);
    void showTransferError(const QString& filename, const QString& errorMsg);  // 【新增】

private slots:
    void tryAutoClose();

private:
    QListWidget*             taskList_;
    QHash<QString, QListWidgetItem*> taskItems_;  // filename → item
    QHash<QString, QProgressBar*>    taskBars_;   // filename → progressbar
    QTimer*                  autoCloseTimer_;

    // 找或新建某个文件名对应的列表行
    void ensureTaskRow(const QString& filename, qint64 totalSize = -1);
};

#endif // TRANSFERWINDOW_H
=======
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
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
