#include <QApplication>
#include <QPushButton>

int main(int argc, char* argv[]) {
  QApplication a(argc, argv);
  QPushButton button("Omg i changed this 2", nullptr);
  button.resize(200, 100);
  button.show();
  return QApplication::exec();
}
