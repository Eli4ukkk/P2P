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
}

void TransferWindow::showTransferStarted(const QString& filename, qint64 totalSize)
{
    show(); // 自动弹出窗口
    activateWindow(); 
    
    filenameLabel_->setText("正在传输: " + filename);
    progressBar_->setValue(0);
    
    double mbSize = totalSize / 1024.0 / 1024.0;
    infoLabel_->setText(QString("总大小: %1 MB").arg(mbSize, 0, 'f', 2));
}

void TransferWindow::updateProgress(const QString& filename, qint64 bytesTransferred, qint64 totalSize)
{
    Q_UNUSED(filename);
    if (totalSize > 0) {
        int percent = (bytesTransferred * 100) / totalSize;
        progressBar_->setValue(percent);
    }
}

void TransferWindow::showTransferFinished(const QString& filename)
{
    filenameLabel_->setText("✅ 传输完成: " + filename);
    progressBar_->setValue(100);
}