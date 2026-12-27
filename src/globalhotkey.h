#ifndef AUTOCLICKER_GLOBALHOTKEY_H
#define AUTOCLICKER_GLOBALHOTKEY_H

#include <QObject>

struct HotkeyBinding {
  Qt::Key key{};
  // Platform key code as reported by QKeyEvent. When 0 the backend derives it
  // from key, which only works for the keys it knows about.
  quint32 nativeVirtualKey{};
};

// A system-wide hotkey which fires even when the application is not focused.
// Each platform supplies its own definition of create() in a separate source
// file, selected in src/CMakeLists.txt.
class GlobalHotkey : public QObject {
  Q_OBJECT

 public:
  // Returns the backend for the current platform, owned by parent
  static GlobalHotkey* create(QObject* parent);

  // Replaces any previously registered key. Returns false if the key is not
  // supported or could not be claimed, e.g. another program already owns it.
  [[nodiscard]] virtual bool registerKey(const HotkeyBinding& binding) = 0;
  virtual void unregisterKey() = 0;

 signals:
  void activated();

 protected:
  using QObject::QObject;
};

#endif  // AUTOCLICKER_GLOBALHOTKEY_H
