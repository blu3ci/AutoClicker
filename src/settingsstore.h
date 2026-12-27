#ifndef AUTOCLICKER_SETTINGSSTORE_H
#define AUTOCLICKER_SETTINGSSTORE_H

#include <QString>

#include "clicksettings.h"
#include "globalhotkey.h"

// Everything restored on the next launch. The defaults apply on first run.
struct AppState {
  int hours{0};
  int mins{0};
  int secs{0};
  int ms{100};
  MouseButton button{MouseButton::Left};
  ClickType type{ClickType::Single};
  bool repeatForever{true};
  int repeatCount{1};
  bool usePickedPosition{false};
  // Kept as text because they may be empty
  QString x;
  QString y;
  HotkeyBinding hotkey{Qt::Key_F6};
};

// Numbers are not range checked, as the file can be edited by hand
namespace SettingsStore {

AppState load();
void save(const AppState& state);

}  // namespace SettingsStore

#endif  // AUTOCLICKER_SETTINGSSTORE_H
