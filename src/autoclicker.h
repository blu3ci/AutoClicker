//
// Created by madad on 12/24/2026.
//

#ifndef AUTOCLICKER_AUTOCLICKER_H
#define AUTOCLICKER_AUTOCLICKER_H

#include <QMainWindow>
#include <QThread>

#include "clicksettings.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class AutoClicker;
}
QT_END_NAMESPACE

class GlobalHotkey;

class AutoClicker : public QMainWindow {
  Q_OBJECT

 public:
  explicit AutoClicker(QWidget* parent = nullptr);
  ~AutoClicker() override;

  void setIsClicking(bool isClicking);

 signals:
  void startClickingThread(const ClickSettings& settings);
  void stopClickingThread();

 private slots:
  void startClicking();
  void stopClicking();
  void toggleClicking();

 private:
  void setUpHotkey();

  Ui::AutoClicker* m_ui;
  QThread m_clickerThread;
  // TODO: positive int validator
  bool m_isClicking{};
};

#endif  // AUTOCLICKER_AUTOCLICKER_H
