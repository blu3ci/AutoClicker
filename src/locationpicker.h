#ifndef AUTOCLICKER_LOCATIONPICKER_H
#define AUTOCLICKER_LOCATIONPICKER_H

#include <QList>
#include <QObject>
#include <QPoint>
#include <QWidget>

// Dims every screen and reports where the user clicks next. Escape cancels.
class LocationPicker : public QObject {
  Q_OBJECT

 public:
  explicit LocationPicker(QObject* parent = nullptr);
  ~LocationPicker() override;

  void start();
  [[nodiscard]] bool isActive() const;

 signals:
  // Position is in native screen coordinates
  void picked(const QPoint& position);
  void cancelled();

 protected:
  bool eventFilter(QObject* watched, QEvent* event) override;

 private:
  void closeOverlays();

  // Top-level windows, so they have no Qt parent to delete them
  QList<QWidget*> m_overlays;
};

#endif  // AUTOCLICKER_LOCATIONPICKER_H
