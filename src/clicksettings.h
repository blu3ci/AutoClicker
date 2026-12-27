#ifndef AUTOCLICKER_CLICKSETTINGS_H
#define AUTOCLICKER_CLICKSETTINGS_H

enum class MouseButton { Left, Right };
enum class ClickType { Single, Double };

// Everything the worker needs for one clicking session
struct ClickSettings {
  int intervalMs{};
  MouseButton button{MouseButton::Left};
  ClickType type{ClickType::Single};
};

#endif  // AUTOCLICKER_CLICKSETTINGS_H
