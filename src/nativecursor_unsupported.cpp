// Fallback for platforms without a backend yet
#include <QCursor>

#include "nativecursor.h"

namespace NativeCursor {

QPoint position() { return QCursor::pos(); }

void setPosition(const QPoint& /*point*/) {}

}  // namespace NativeCursor
