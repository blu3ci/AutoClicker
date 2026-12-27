#include "clickworker.h"

#include "nativecursor.h"

#include <QtSystemDetection>

#ifdef Q_OS_WIN
#include <windows.h>
#endif

ClickWorker::ClickWorker(QObject* parent) : QObject(parent) {}

void ClickWorker::startClicking(const ClickSettings& settings) {
  m_settings = settings;
  m_clicksDone = 0;
  if (!m_timer) {
    m_timer = new QTimer(this);
    m_timer->setTimerType(Qt::PreciseTimer);
    connect(m_timer, &QTimer::timeout, this, &ClickWorker::performClick);
  }
  m_timer->start(m_settings.intervalMs);
  emit statusChanged(true);
}

void ClickWorker::stopClicking() {
  if (m_timer && m_timer->isActive()) {
    m_timer->stop();
  }
  emit statusChanged(false);
}

void ClickWorker::performClick() {
  if (m_settings.position) {
    NativeCursor::setPosition(*m_settings.position);
  }

#ifdef Q_OS_WIN
  const bool isLeft = m_settings.button == MouseButton::Left;

  INPUT down{};
  down.type = INPUT_MOUSE;
  down.mi.dwFlags = isLeft ? MOUSEEVENTF_LEFTDOWN : MOUSEEVENTF_RIGHTDOWN;

  INPUT up{};
  up.type = INPUT_MOUSE;
  up.mi.dwFlags = isLeft ? MOUSEEVENTF_LEFTUP : MOUSEEVENTF_RIGHTUP;

  // A double click is two down/up pairs sent together
  INPUT inputs[] = {down, up, down, up};
  const UINT count = m_settings.type == ClickType::Double ? 4 : 2;
  SendInput(count, inputs, sizeof(INPUT));
#endif

  if (m_settings.repeatCount && ++m_clicksDone >= *m_settings.repeatCount) {
    stopClicking();
  }
}
