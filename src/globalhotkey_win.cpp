#include <windows.h>

#include <QAbstractNativeEventFilter>
#include <QCoreApplication>
#include <optional>

#include "globalhotkey.h"

namespace {

// Without a native code, only function keys are mapped
std::optional<UINT> toVirtualKey(const HotkeyBinding& binding) {
  if (binding.nativeVirtualKey != 0) {
    return binding.nativeVirtualKey;
  }
  const Qt::Key key = binding.key;
  if (key >= Qt::Key_F1 && key <= Qt::Key_F24) {
    return static_cast<UINT>(VK_F1 + (key - Qt::Key_F1));
  }
  return std::nullopt;
}

class WinGlobalHotkey final : public GlobalHotkey, public QAbstractNativeEventFilter {
 public:
  explicit WinGlobalHotkey(QObject* parent) : GlobalHotkey(parent) {
    QCoreApplication::instance()->installNativeEventFilter(this);
  }

  // ~QAbstractNativeEventFilter removes the filter itself
  ~WinGlobalHotkey() override { release(); }

  Q_DISABLE_COPY_MOVE(WinGlobalHotkey)

  bool registerKey(const HotkeyBinding& binding) override {
    release();
    const auto virtualKey = toVirtualKey(binding);
    if (!virtualKey) {
      return false;
    }
    // With no window, WM_HOTKEY is posted to this thread's message queue.
    // MOD_NOREPEAT stops a held key from toggling over and over.
    m_registered = RegisterHotKey(nullptr, m_id, MOD_NOREPEAT, *virtualKey) != 0;
    return m_registered;
  }

  void unregisterKey() override { release(); }

  bool nativeEventFilter(const QByteArray& /*eventType*/, void* message, qintptr* /*result*/) override {
    const auto* msg = static_cast<const MSG*>(message);
    if (msg->message != WM_HOTKEY || msg->wParam != static_cast<WPARAM>(m_id)) {
      return false;
    }
    emit activated();
    return true;
  }

 private:
  // Non-virtual, so it is safe to call from the destructor
  void release() {
    if (m_registered) {
      UnregisterHotKey(nullptr, m_id);
      m_registered = false;
    }
  }

  // Hotkey ids must be unique within the thread
  static inline int s_nextId{1};

  const int m_id{s_nextId++};
  bool m_registered{};
};

}  // namespace

GlobalHotkey* GlobalHotkey::create(QObject* parent) { return new WinGlobalHotkey(parent); }
