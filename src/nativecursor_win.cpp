#include <windows.h>

#include "nativecursor.h"

namespace NativeCursor {

QPoint position() {
  POINT point{};
  GetCursorPos(&point);
  return {point.x, point.y};
}

void setPosition(const QPoint& point) { SetCursorPos(point.x(), point.y()); }

}  // namespace NativeCursor
