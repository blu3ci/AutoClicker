#include <QApplication>
#include <QSettings>

#include "autoclicker.h"

int main(int argc, char* argv[]) {
  QApplication a(argc, argv);
  QApplication::setOrganizationName(APP_VENDOR);
  QApplication::setApplicationName(APP_NAME);
  QApplication::setApplicationVersion(APP_VERSION);
  AutoClicker ac;
  ac.show();
  return QApplication::exec();
}
