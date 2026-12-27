#include "locationpicker.h"

#include <QGuiApplication>
#include <QKeyEvent>
#include <QScreen>

#include "nativecursor.h"

namespace {
constexpr qreal kOverlayOpacity{0.25};
}  // namespace

LocationPicker::LocationPicker(QObject* parent) : QObject(parent) {}

LocationPicker::~LocationPicker() { qDeleteAll(m_overlays); }

bool LocationPicker::isActive() const { return !m_overlays.isEmpty(); }

void LocationPicker::start() {
  if (isActive()) {
    return;
  }
  // One window per screen copes with monitors that have different scaling
  for (QScreen* screen : QGuiApplication::screens()) {
    auto* overlay = new QWidget(nullptr, Qt::Tool | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    overlay->setStyleSheet("background-color: black;");
    overlay->setWindowOpacity(kOverlayOpacity);
    overlay->setCursor(Qt::CrossCursor);
    overlay->setScreen(screen);
    overlay->setGeometry(screen->geometry());
    overlay->installEventFilter(this);
    overlay->show();
    overlay->activateWindow();
    m_overlays.append(overlay);
  }
}

bool LocationPicker::eventFilter(QObject* watched, QEvent* event) {
  // Act on release so no part of the click reaches the window underneath
  if (event->type() == QEvent::MouseButtonRelease) {
    const QPoint position = NativeCursor::position();
    closeOverlays();
    emit picked(position);
    return true;
  }
  if (event->type() == QEvent::KeyPress && static_cast<QKeyEvent*>(event)->key() == Qt::Key_Escape) {
    closeOverlays();
    emit cancelled();
    return true;
  }
  return QObject::eventFilter(watched, event);
}

void LocationPicker::closeOverlays() {
  // deleteLater because this runs while an overlay is handling an event
  for (QWidget* overlay : std::as_const(m_overlays)) {
    overlay->hide();
    overlay->deleteLater();
  }
  m_overlays.clear();
}
