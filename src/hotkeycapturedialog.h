#ifndef AUTOCLICKER_HOTKEYCAPTUREDIALOG_H
#define AUTOCLICKER_HOTKEYCAPTUREDIALOG_H

#include <QDialog>
#include <optional>

#include "globalhotkey.h"

// Waits for the user to press the key to use as the hotkey. Escape cancels.
class HotkeyCaptureDialog : public QDialog {
  Q_OBJECT

 public:
  explicit HotkeyCaptureDialog(QWidget* parent = nullptr);

  // Set once the dialog has been accepted
  [[nodiscard]] std::optional<HotkeyBinding> binding() const { return m_binding; }

 protected:
  // Overrides event() so Tab, Enter and shortcuts can be captured too
  bool event(QEvent* event) override;

 private:
  std::optional<HotkeyBinding> m_binding;
};

#endif  // AUTOCLICKER_HOTKEYCAPTUREDIALOG_H
