/*
 * TransferWindow：传输进度窗口。
 *
 * 【优化】
 *  - 支持同时显示多个传输任务（用 QListWidget 列表替代单行 Label）
 *  - 新增错误提示（红色行）
 *  - 传输完成 3s 后自动关闭窗口（可选）
 */
#ifndef TRANSFERWINDOW_H
#define TRANSFERWINDOW_H

#include <QWidget>
#include <QProgressBar>
#include <QLabel>
#include <QVBoxLayout>
#include <QListWidget>
#include <QTimer>
#include <QHash>

class TransferWindow : public QWidget
{
    Q_OBJECT
public:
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
