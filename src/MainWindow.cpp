#include "MainWindow.h"
#include <QApplication>
#include <QHBoxLayout>
#include <QMessageBox>
#include <QProcessEnvironment>
#include <QVBoxLayout>
#include <QWidget>
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent),
 devices_(new QComboBox(this)), resolution_(new QComboBox(this)),
 fps_(new QComboBox(this)), bitrate_(new QComboBox(this)),
 status_(new QLabel("Отключено", this)), log_(new QPlainTextEdit(this)),
 connect_(new QPushButton("Запустить трансляцию", this)),
 disconnect_(new QPushButton("Остановить", this)),
 adb_(new QProcess(this)), mirror_(new QProcess(this)), poll_(new QTimer(this)) {
 setWindowTitle("Phonnk — Android на ПК"); resize(760,520);
 auto *root=new QWidget(this); auto *layout=new QVBoxLayout(root);
 auto *deviceRow=new QHBoxLayout;
 deviceRow->addWidget(new QLabel("Устройство:",this)); devices_->setMinimumWidth(260);
 deviceRow->addWidget(devices_,1); auto *refresh=new QPushButton("Обновить",this);
 deviceRow->addWidget(refresh); layout->addLayout(deviceRow);
 auto *settings=new QHBoxLayout;
 resolution_->addItems({"Без ограничения","1920","1600","1280","1024"});
 fps_->addItems({"60","30","90","120"}); bitrate_->addItems({"8M","12M","16M","24M","32M"});
 settings->addWidget(new QLabel("Макс. ширина:",this)); settings->addWidget(resolution_);
 settings->addWidget(new QLabel("FPS:",this)); settings->addWidget(fps_);
 settings->addWidget(new QLabel("Битрейт:",this)); settings->addWidget(bitrate_);
 layout->addLayout(settings);
 auto *actions=new QHBoxLayout; actions->addWidget(connect_); actions->addWidget(disconnect_);
 actions->addStretch(); actions->addWidget(status_); layout->addLayout(actions);
 log_->setReadOnly(true); log_->setPlaceholderText("Сообщения ADB и Phonnk…"); layout->addWidget(log_,1);
 setCentralWidget(root);
 connect(refresh,&QPushButton::clicked,this,&MainWindow::refreshDevices);
 connect(connect_,&QPushButton::clicked,this,&MainWindow::startMirror);
 connect(disconnect_,&QPushButton::clicked,this,&MainWindow::stopMirror);
 connect(adb_,&QProcess::finished,this,&MainWindow::handleAdbFinished);
 connect(adb_,&QProcess::readyReadStandardError,this,[this]{appendLog(QString::fromLocal8Bit(adb_->readAllStandardError()).trimmed());});
 connect(adb_,&QProcess::errorOccurred,this,[this](QProcess::ProcessError){appendLog("Ошибка запуска ADB: "+adb_->errorString()); status_->setText("ADB недоступен");});
 connect(mirror_,&QProcess::readyReadStandardError,this,[this]{appendLog(QString::fromLocal8Bit(mirror_->readAllStandardError()).trimmed());});
 connect(mirror_,&QProcess::finished,this,[this](int,QProcess::ExitStatus){
  connect_->setEnabled(true); disconnect_->setEnabled(false); status_->setText("Трансляция завершена");
 });
 connect(mirror_,&QProcess::errorOccurred,this,[this](QProcess::ProcessError){appendLog("Ошибка scrcpy: "+mirror_->errorString());});
 connect(poll_,&QTimer::timeout,this,&MainWindow::refreshDevices); poll_->start(5000);
 disconnect_->setEnabled(false); refreshDevices();
}
QString MainWindow::adbExecutable() const { return QProcessEnvironment::systemEnvironment().value("PHONNK_ADB","adb"); }
QString MainWindow::scrcpyExecutable() const { return QProcessEnvironment::systemEnvironment().value("PHONNK_SCRCPY","scrcpy"); }
void MainWindow::appendLog(const QString &line) { if(!line.isEmpty()) log_->appendPlainText(line); }
void MainWindow::refreshDevices() {
 if(adb_->state()!=QProcess::NotRunning) return;
 adb_->setProperty("operation","devices"); adb_->start(adbExecutable(),{"devices"});
}
void MainWindow::handleAdbFinished(int,QProcess::ExitStatus) {
 if(adb_->property("operation").toString()!="devices") return;
 const QString output=QString::fromLocal8Bit(adb_->readAllStandardOutput());
 const QString previous=devices_->currentData().toString(); devices_->clear();
 for(const QString &line:output.split('\n')) {
  const QString trimmed=line.trimmed(); if(!trimmed.endsWith("\tdevice")) continue;
  devices_->addItem(trimmed.section('\t',0,0),trimmed.section('\t',0,0));
 }
 const int oldIndex=devices_->findData(previous); if(oldIndex>=0) devices_->setCurrentIndex(oldIndex);
 status_->setText(devices_->count()?"Телефон найден":"Ожидание телефона");
 if(output.isEmpty()) appendLog("ADB не вернул список устройств. Проверьте Android Platform Tools и USB-отладку.");
}
void MainWindow::startMirror() {
 if(mirror_->state()!=QProcess::NotRunning) return;
 if(devices_->currentData().toString().isEmpty()) {
  QMessageBox::warning(this,"Phonnk","Телефон не найден. Подключите USB, включите USB-отладку, подтвердите доступ на телефоне и обновите список."); return;
 }
 QStringList args{"--serial",devices_->currentData().toString(),"--video-bit-rate",bitrate_->currentText(),
                  "--max-fps",fps_->currentText(),"--stay-awake"};
 if(resolution_->currentIndex()!=0) args<<"--max-size"<<resolution_->currentText();
 args<<"--keyboard=uhid"<<"--mouse=uhid";
 appendLog("Запуск scrcpy: "+scrcpyExecutable()+" "+args.join(' '));
 mirror_->start(scrcpyExecutable(),args);
 if(!mirror_->waitForStarted(2500)) {
  QMessageBox::critical(this,"Phonnk","Не удалось запустить scrcpy. Установите scrcpy и добавьте его в PATH либо задайте PHONNK_SCRCPY.");
  appendLog(mirror_->errorString()); return;
 }
 connect_->setEnabled(false); disconnect_->setEnabled(true); status_->setText("Трансляция запущена");
}
void MainWindow::stopMirror() {
 if(mirror_->state()!=QProcess::NotRunning) { mirror_->terminate(); if(!mirror_->waitForFinished(1500)) mirror_->kill(); }
 connect_->setEnabled(true); disconnect_->setEnabled(false); status_->setText("Остановлено");
}
