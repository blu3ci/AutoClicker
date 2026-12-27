#ifndef AUTOCLICKER_CLICKWORKER_H
#define AUTOCLICKER_CLICKWORKER_H

#include <QObject>
#include <QTimer>

#include "clicksettings.h"

class ClickWorker : public QObject {
  Q_OBJECT
 public:
  explicit ClickWorker(QObject* parent = nullptr);

 public slots:
  void startClicking(const ClickSettings& settings);
  void stopClicking();

 signals:
  void statusChanged(bool isClicking);

 private slots:
  void performClick();

 private:
  QTimer* m_timer{};
  ClickSettings m_settings;
  int m_clicksDone{};
};

#endif  // AUTOCLICKER_CLICKWORKER_H
