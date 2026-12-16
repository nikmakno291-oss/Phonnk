#pragma once
#include <QMainWindow>
#include <QProcess>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QTimer>
class MainWindow final : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
private slots:
    void refreshDevices();
    void startMirror();
    void stopMirror();
    void handleAdbFinished(int exitCode, QProcess::ExitStatus status);
private:
    void appendLog(const QString &line);
    QString adbExecutable() const;
    QString scrcpyExecutable() const;
    QComboBox *devices_;
    QComboBox *resolution_;
    QComboBox *fps_;
    QComboBox *bitrate_;
    QLabel *status_;
    QPlainTextEdit *log_;
    QPushButton *connect_;
    QPushButton *disconnect_;
    QProcess *adb_;
    QProcess *mirror_;
    QTimer *poll_;
};
