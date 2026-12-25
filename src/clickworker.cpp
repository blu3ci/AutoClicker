#include "clickworker.h"

#include <QtSystemDetection>

#ifdef Q_OS_WIN
#include <windows.h>
#endif

ClickWorker::ClickWorker(QObject* parent) : QObject(parent) {}

void ClickWorker::startClicking(int intervalMs) {
  if (!m_timer) {
    m_timer = new QTimer(this);
    m_timer->setTimerType(Qt::PreciseTimer);
    connect(m_timer, &QTimer::timeout, this, &ClickWorker::performClick);
  }
  m_timer->start(intervalMs);
  emit statusChanged(true);
}

void ClickWorker::stopClicking() {
  if (m_timer && m_timer->isActive()) {
    m_timer->stop();
  }
  emit statusChanged(false);
}

void ClickWorker::performClick() {
#ifdef Q_OS_WIN
  INPUT inputs[2] = {};

  inputs[0].type = INPUT_MOUSE;
  inputs[0].mi.dwFlags = MOUSEEVENTF_LEFTDOWN;

  inputs[1].type = INPUT_MOUSE;
  inputs[1].mi.dwFlags = MOUSEEVENTF_LEFTUP;

  SendInput(2, inputs, sizeof(INPUT));
#endif
}