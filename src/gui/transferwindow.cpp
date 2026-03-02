<<<<<<< HEAD
#include <QHBoxLayout>
#include <QListWidgetItem>
#include <QFileInfo>

#include "transferwindow.h"

TransferWindow::TransferWindow(QWidget* parent)
    : QWidget(parent),
      taskList_(new QListWidget(this)),
      autoCloseTimer_(new QTimer(this))
{
    setWindowTitle("NitroShare - 传输进度");
    setMinimumSize(400, 200);
    resize(480, 300);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(new QLabel("传输任务：", this));
    layout->addWidget(taskList_);

    autoCloseTimer_->setSingleShot(true);
    autoCloseTimer_->setInterval(3000);  // 3s 后自动关闭
    connect(autoCloseTimer_, &QTimer::timeout, this, &TransferWindow::tryAutoClose);
}

// 确保列表里有这个文件名对应的行
void TransferWindow::ensureTaskRow(const QString& filename, qint64 totalSize)
{
    if (taskItems_.contains(filename)) return;

    // 创建一个容器 widget 放在 list item 里
    QWidget*     rowWidget  = new QWidget();
    QHBoxLayout* rowLayout  = new QHBoxLayout(rowWidget);
    rowLayout->setContentsMargins(4, 2, 4, 2);

    QLabel* nameLabel = new QLabel(QFileInfo(filename).fileName());
    nameLabel->setMinimumWidth(180);
    nameLabel->setMaximumWidth(200);
    nameLabel->setToolTip(filename);  // 悬停显示完整相对路径

    QProgressBar* bar = new QProgressBar();
    bar->setRange(0, 100);
    bar->setValue(0);

    QLabel* sizeLabel = new QLabel(
        totalSize > 0 ? QString("%1 KB").arg(totalSize / 1024) : "");
    sizeLabel->setMinimumWidth(70);
    sizeLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    rowLayout->addWidget(nameLabel);
    rowLayout->addWidget(bar, 1);
    rowLayout->addWidget(sizeLabel);
    rowWidget->setLayout(rowLayout);

    QListWidgetItem* item = new QListWidgetItem(taskList_);
    item->setSizeHint(rowWidget->sizeHint());
    taskList_->addItem(item);
    taskList_->setItemWidget(item, rowWidget);

    taskItems_[filename] = item;
    taskBars_[filename]  = bar;
=======
#include "transferwindow.h"

TransferWindow::TransferWindow(QWidget *parent) : QWidget(parent)
{
    this -> setWindowTitle("NitroShare - 传输进度");
    this -> setFixedSize(350, 120);

    QVBoxLayout* layout = new QVBoxLayout(this);

    filenameLabel_ = new QLabel("等待传输...", this);
    layout->addWidget(filenameLabel_);

    progressBar_ = new QProgressBar(this);
    progressBar_->setRange(0, 100);
    progressBar_->setValue(0);
    layout->addWidget(progressBar_);

    infoLabel_ = new QLabel("", this);
    layout->addWidget(infoLabel_);
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

void TransferWindow::showTransferStarted(const QString& filename, qint64 totalSize)
{
<<<<<<< HEAD
    show();
    activateWindow();
    autoCloseTimer_->stop();
    ensureTaskRow(filename, totalSize);
=======
    show(); // 自动弹出窗口
    activateWindow(); 
    
    filenameLabel_->setText("正在传输: " + filename);
    progressBar_->setValue(0);
    
    double mbSize = totalSize / 1024.0 / 1024.0;
    infoLabel_->setText(QString("总大小: %1 MB").arg(mbSize, 0, 'f', 2));
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
}

void TransferWindow::updateProgress(const QString& filename, qint64 bytesTransferred, qint64 totalSize)
{
<<<<<<< HEAD
    ensureTaskRow(filename, totalSize);
    if (taskBars_.contains(filename) && totalSize > 0) {
        taskBars_[filename]->setValue(static_cast<int>(bytesTransferred * 100 / totalSize));
=======
    Q_UNUSED(filename);
    if (totalSize > 0) {
        int percent = (bytesTransferred * 100) / totalSize;
        progressBar_->setValue(percent);
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
    }
}

void TransferWindow::showTransferFinished(const QString& filename)
{
<<<<<<< HEAD
    ensureTaskRow(filename);
    if (taskBars_.contains(filename)) {
        taskBars_[filename]->setValue(100);
        taskBars_[filename]->setFormat("完成 ✓");
        // 变绿
        taskBars_[filename]->setStyleSheet("QProgressBar::chunk { background-color: #4CAF50; }");
    }
    // 检查是否所有任务都完成了
    autoCloseTimer_->start();
}

void TransferWindow::showTransferError(const QString& filename, const QString& errorMsg)
{
    ensureTaskRow(filename);
    if (taskBars_.contains(filename)) {
        taskBars_[filename]->setFormat("失败: " + errorMsg);
        taskBars_[filename]->setStyleSheet("QProgressBar::chunk { background-color: #f44336; }");
    }
}

void TransferWindow::tryAutoClose()
{
    // 检查是否所有进度条都已完成（100%）
    bool allDone = true;
    for (auto bar : taskBars_) {
        if (bar->value() < 100) { allDone = false; break; }
    }
    if (allDone) {
        // 关窗口并清空列表，为下次传输准备
        hide();
        taskList_->clear();
        taskItems_.clear();
        taskBars_.clear();
    }
}
=======
    filenameLabel_->setText("✅ 传输完成: " + filename);
    progressBar_->setValue(100);
}
>>>>>>> bac5a55273b403bb62cfcbd1266bc284c39aeae1
