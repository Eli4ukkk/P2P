#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QFileDialog>
#include <QMessageBox>

#include "settingsdialog.h"
#include "settings.h"

SettingsDialog::SettingsDialog(QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle("NitroShare - 设置");
    setFixedSize(400, 160);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    // ── 表单布局 ──
    QFormLayout* form = new QFormLayout();

    nameEdit_ = new QLineEdit(Settings::deviceName(), this);
    form->addRow("设备名称：", nameEdit_);

    QHBoxLayout* dirRow = new QHBoxLayout();
    dirEdit_   = new QLineEdit(Settings::downloadDirectory(), this);
    browseBtn_ = new QPushButton("浏览...", this);
    browseBtn_->setFixedWidth(60);
    dirRow->addWidget(dirEdit_);
    dirRow->addWidget(browseBtn_);
    form->addRow("接收文件夹：", dirRow);

    // ── 按钮行 ──
    QHBoxLayout* btnRow = new QHBoxLayout();
    saveBtn_   = new QPushButton("保存", this);
    cancelBtn_ = new QPushButton("取消", this);
    btnRow->addStretch();
    btnRow->addWidget(saveBtn_);
    btnRow->addWidget(cancelBtn_);

    // ── 主布局 ──
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addLayout(form);
    mainLayout->addStretch();
    mainLayout->addLayout(btnRow);

    connect(browseBtn_, &QPushButton::clicked, this, &SettingsDialog::onBrowseClicked);
    connect(saveBtn_,   &QPushButton::clicked, this, &SettingsDialog::onSaveClicked);
    connect(cancelBtn_, &QPushButton::clicked, this, &QDialog::reject);
}

void SettingsDialog::onBrowseClicked()
{
    QString dir = QFileDialog::getExistingDirectory(
        this,
        "选择接收文件夹",
        dirEdit_->text()
    );
    if (!dir.isEmpty()) {
        dirEdit_->setText(dir);
    }
}

void SettingsDialog::onSaveClicked()
{
    QString name = nameEdit_->text().trimmed();
    QString dir  = dirEdit_->text().trimmed();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "提示", "设备名称不能为空");
        return;
    }
    if (dir.isEmpty()) {
        QMessageBox::warning(this, "提示", "接收文件夹不能为空");
        return;
    }

    Settings::setDeviceName(name);
    Settings::setDownloadDirectory(dir);

    QMessageBox::information(this, "已保存", "设置已保存，设备名将在下次广播时生效。");
    accept();
}
