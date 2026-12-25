//
// Created by madad on 12/24/2026.
//

#ifndef AUTOCLICKER_AUTOCLICKER_H
#define AUTOCLICKER_AUTOCLICKER_H

#include <QIntValidator>
#include <QMainWindow>
#include <QThread>
#include <memory>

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

  void setIsClicking(bool isClicking);

 signals:
  void startClickingThread(int intervalMs);
  void stopClickingThread();

 private slots:
  void startClicking();
  void stopClicking();

 private:
  static constexpr int s_minClickTime{0};
  static constexpr int s_maxClickTime{999};
  Ui::AutoClicker* m_ui;
  QThread m_clickerThread;
  std::unique_ptr<QIntValidator> m_clickTimeIntValidator;
  // std::unique_ptr<QIntValidator> m_posIntValidator; TODO
  bool m_isClicking{};
};

#endif  // AUTOCLICKER_AUTOCLICKER_H
