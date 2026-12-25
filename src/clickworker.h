#ifndef AUTOCLICKER_CLICKWORKER_H
#define AUTOCLICKER_CLICKWORKER_H

#include <QObject>
#include <QTimer>

class ClickWorker : public QObject {
  Q_OBJECT
 public:
  explicit ClickWorker(QObject* parent = nullptr);

 public slots:
  void startClicking(int intervalMs);
  void stopClicking();

 signals:
  void statusChanged(bool isClicking);

 private slots:
  void performClick();

 private:
  QTimer* m_timer{};
};

#endif  // AUTOCLICKER_CLICKWORKER_H
