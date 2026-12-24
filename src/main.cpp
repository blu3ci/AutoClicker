#include <QApplication>

#include "autoclicker.h"

int main(int argc, char* argv[]) {
  QApplication a(argc, argv);
  AutoClicker ac;
  ac.show();
  return QApplication::exec();
}
