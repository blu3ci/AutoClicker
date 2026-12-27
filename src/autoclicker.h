//
// Created by madad on 12/24/2026.
//

#ifndef AUTOCLICKER_AUTOCLICKER_H
#define AUTOCLICKER_AUTOCLICKER_H

#include <QMainWindow>
#include <QThread>

#include "clicksettings.h"
#include "globalhotkey.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class AutoClicker;
}
QT_END_NAMESPACE

class LocationPicker;

class AutoClicker : public QMainWindow {
  Q_OBJECT

 public:
  explicit AutoClicker(QWidget* parent = nullptr);
  ~AutoClicker() override;

  void setIsClicking(bool isClicking);

 protected:
  void closeEvent(QCloseEvent* event) override;

 signals:
  void startClickingThread(const ClickSettings& settings);
  void stopClickingThread();

 private slots:
  void startClicking();
  void stopClicking();
  void toggleClicking();
  void changeHotkey();
  void showHelp();

 private:
  void setUpHotkey();
  // Makes binding the active hotkey, or reports why it could not
  bool applyHotkey(const HotkeyBinding& binding);
  void showHotkeyOnButtons();
  void setUpLocationPicker();
  void loadAppState();
  void saveAppState() const;

  Ui::AutoClicker* m_ui;
  QThread m_clickerThread;
  LocationPicker* m_locationPicker{};
  GlobalHotkey* m_hotkey{};
  HotkeyBinding m_hotkeyBinding{Qt::Key_F6};
  // TODO: positive int validator
  bool m_isClicking{};
};

#endif  // AUTOCLICKER_AUTOCLICKER_H
