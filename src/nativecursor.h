#ifndef AUTOCLICKER_NATIVECURSOR_H
#define AUTOCLICKER_NATIVECURSOR_H

#include <QPoint>

// Cursor access in the platform's own screen coordinates, which can differ from
// Qt's scaled ones. Each platform has its own source file.
namespace NativeCursor {

QPoint position();
void setPosition(const QPoint& point);

}  // namespace NativeCursor

#endif  // AUTOCLICKER_NATIVECURSOR_H
