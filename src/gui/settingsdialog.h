#ifndef SETTINGS_DIALOG_H
#define SETTINGS_DIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

/**
 * SettingsDialog —— 设置界面
 *
 * 提供两项配置：
 *   1. 设备名称（修改后立即生效，下次广播时对方可看到新名字）
 *   2. 接收文件夹路径（点击"浏览"用文件夹选择器选取）
 */
class SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SettingsDialog(QWidget* parent = nullptr);

private slots:
    void onBrowseClicked();
    void onSaveClicked();

private:
    QLineEdit*   nameEdit_;
    QLineEdit*   dirEdit_;
    QPushButton* browseBtn_;
    QPushButton* saveBtn_;
    QPushButton* cancelBtn_;
};

#endif // SETTINGS_DIALOG_H
