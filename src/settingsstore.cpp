#include "settingsstore.h"

#include <QSettings>

namespace {

constexpr auto kHours = "interval/hours";
constexpr auto kMins = "interval/mins";
constexpr auto kSecs = "interval/secs";
constexpr auto kMs = "interval/ms";
constexpr auto kRightButton = "click/rightButton";
constexpr auto kDoubleClick = "click/double";
constexpr auto kRepeatForever = "repeat/forever";
constexpr auto kRepeatCount = "repeat/count";
constexpr auto kUsePosition = "position/usePicked";
constexpr auto kX = "position/x";
constexpr auto kY = "position/y";
constexpr auto kHotkey = "hotkey/key";
constexpr auto kHotkeyNative = "hotkey/nativeVirtualKey";

}  // namespace

namespace SettingsStore {

AppState load() {
  const QSettings settings;
  AppState state;

  state.hours = settings.value(kHours, state.hours).toInt();
  state.mins = settings.value(kMins, state.mins).toInt();
  state.secs = settings.value(kSecs, state.secs).toInt();
  state.ms = settings.value(kMs, state.ms).toInt();
  state.button = settings.value(kRightButton, false).toBool() ? MouseButton::Right : MouseButton::Left;
  state.type = settings.value(kDoubleClick, false).toBool() ? ClickType::Double : ClickType::Single;
  state.repeatForever = settings.value(kRepeatForever, state.repeatForever).toBool();
  state.repeatCount = settings.value(kRepeatCount, state.repeatCount).toInt();
  state.usePickedPosition = settings.value(kUsePosition, state.usePickedPosition).toBool();
  state.x = settings.value(kX).toString();
  state.y = settings.value(kY).toString();

  // Keep the default unless a usable key was stored
  const int key = settings.value(kHotkey).toInt();
  if (key != 0) {
    state.hotkey = {static_cast<Qt::Key>(key), settings.value(kHotkeyNative).toUInt()};
  }
  return state;
}

void save(const AppState& state) {
  QSettings settings;

  settings.setValue(kHours, state.hours);
  settings.setValue(kMins, state.mins);
  settings.setValue(kSecs, state.secs);
  settings.setValue(kMs, state.ms);
  settings.setValue(kRightButton, state.button == MouseButton::Right);
  settings.setValue(kDoubleClick, state.type == ClickType::Double);
  settings.setValue(kRepeatForever, state.repeatForever);
  settings.setValue(kRepeatCount, state.repeatCount);
  settings.setValue(kUsePosition, state.usePickedPosition);
  settings.setValue(kX, state.x);
  settings.setValue(kY, state.y);
  settings.setValue(kHotkey, static_cast<int>(state.hotkey.key));
  settings.setValue(kHotkeyNative, state.hotkey.nativeVirtualKey);
}

}  // namespace SettingsStore
