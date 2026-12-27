#ifndef AUTOCLICKER_CLICKSETTINGS_H
#define AUTOCLICKER_CLICKSETTINGS_H

#include <QPoint>
#include <optional>

enum class MouseButton { Left, Right };
enum class ClickType { Single, Double };

// Everything the worker needs for one clicking session
struct ClickSettings {
  int intervalMs{};
  MouseButton button{MouseButton::Left};
  ClickType type{ClickType::Single};
  // Empty means repeat until stopped. A double click counts once.
  std::optional<int> repeatCount;
  // Native screen coordinates. Empty means click wherever the cursor is.
  std::optional<QPoint> position;
};

#endif  // AUTOCLICKER_CLICKSETTINGS_H
