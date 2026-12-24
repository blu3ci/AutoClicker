//
// Created by madad on 12/24/2026.
//

#ifndef AUTOCLICKER_AUTOCLICKER_H
#define AUTOCLICKER_AUTOCLICKER_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class AutoClicker;
}
QT_END_NAMESPACE

class AutoClicker : public QMainWindow {
  Q_OBJECT

 public:
  explicit AutoClicker(QWidget* parent = nullptr);
  ~AutoClicker() override;

 private:
  Ui::AutoClicker* ui;
};

#endif  // AUTOCLICKER_AUTOCLICKER_H
