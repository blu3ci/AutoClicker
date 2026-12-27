#include "hotkeycapturedialog.h"

#include <QKeyEvent>
#include <QLabel>
#include <QVBoxLayout>

namespace {

bool isModifier(const int key) {
  return key == Qt::Key_Shift || key == Qt::Key_Control || key == Qt::Key_Alt || key == Qt::Key_AltGr ||
         key == Qt::Key_Meta;
}

}  // namespace

HotkeyCaptureDialog::HotkeyCaptureDialog(QWidget* parent) : QDialog(parent) {
  setWindowTitle(tr("Hotkey setting"));
  auto* layout = new QVBoxLayout(this);
  layout->addWidget(new QLabel(tr("Press the new hotkey, or Esc to cancel"), this));
}

bool HotkeyCaptureDialog::event(QEvent* event) {
  if (event->type() == QEvent::ShortcutOverride) {
    event->accept();  // deliver it as a normal key press
    return true;
  }
  if (event->type() != QEvent::KeyPress) {
    return QDialog::event(event);
  }

  const auto* keyEvent = static_cast<QKeyEvent*>(event);
  const int key = keyEvent->key();
  if (key == Qt::Key_Escape) {
    reject();
  } else if (!keyEvent->isAutoRepeat() && !isModifier(key) && key != Qt::Key_unknown) {
    m_binding = HotkeyBinding{static_cast<Qt::Key>(key), keyEvent->nativeVirtualKey()};
    accept();
  }
  return true;
}
