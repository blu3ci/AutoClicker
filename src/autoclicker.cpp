#include "autoclicker.h"

#include <iostream>

#include "clickworker.h"
#include "ui_AutoClicker.h"

AutoClicker::AutoClicker(QWidget* parent)
    : QMainWindow(parent),
      m_ui(new Ui::AutoClicker),
      m_clickTimeIntValidator(std::make_unique<QIntValidator>(s_minClickTime, s_maxClickTime)) {
  m_ui->setupUi(this);

  auto* worker = new ClickWorker;
  worker->moveToThread(&m_clickerThread);
  connect(&m_clickerThread, &QThread::finished, worker, &QObject::deleteLater);
  connect(this, &AutoClicker::startClickingThread, worker, &ClickWorker::startClicking);
  connect(this, &AutoClicker::stopClickingThread, worker, &ClickWorker::stopClicking);
  connect(worker, &ClickWorker::statusChanged, this, [this](const bool running) -> void { setIsClicking(running); });
  m_clickerThread.start();

  m_ui->hoursEdit->setValidator(m_clickTimeIntValidator.get());
  m_ui->minsEdit->setValidator(m_clickTimeIntValidator.get());
  m_ui->secsEdit->setValidator(m_clickTimeIntValidator.get());
  m_ui->msEdit->setValidator(m_clickTimeIntValidator.get());

  setIsClicking(false);
  connect(m_ui->startBtn, &QPushButton::clicked, this, &AutoClicker::startClicking);
  connect(m_ui->stopBtn, &QPushButton::clicked, this, &AutoClicker::stopClicking);
}

AutoClicker::~AutoClicker() {
  delete m_ui;
  m_clickerThread.quit();
  m_clickerThread.wait();
}

void AutoClicker::setIsClicking(const bool isClicking) {
  m_isClicking = isClicking;
  m_ui->startBtn->setDisabled(m_isClicking);
  m_ui->stopBtn->setDisabled(!m_isClicking);
}

void AutoClicker::startClicking() {
  setIsClicking(true);
  emit startClickingThread(2000);
}

void AutoClicker::stopClicking() {
  setIsClicking(false);
  emit stopClickingThread();
}