#include "autoclicker.h"

#include <QIntValidator>
#include <QRegularExpressionValidator>
#include <QStatusBar>
#include <algorithm>
#include <iostream>
#include <limits>

#include "clickworker.h"
#include "globalhotkey.h"
#include "locationpicker.h"
#include "ui_AutoClicker.h"

namespace {
constexpr Qt::Key kToggleKey{Qt::Key_F6};
constexpr qint64 kMsPerSecond{1000};
constexpr qint64 kMsPerMinute{60 * kMsPerSecond};
constexpr qint64 kMsPerHour{60 * kMsPerMinute};
constexpr int kMinClickTime{0};
constexpr int kMaxMilliseconds{999};
constexpr int kStatusMessageMs{5000};
// Largest hour count that still fits in the int millisecond interval
constexpr int kMaxHours{static_cast<int>(std::numeric_limits<int>::max() / kMsPerHour)};
}  // namespace

AutoClicker::AutoClicker(QWidget* parent)
    : QMainWindow(parent), m_ui(new Ui::AutoClicker) {
  m_ui->setupUi(this);

  auto* worker = new ClickWorker;
  worker->moveToThread(&m_clickerThread);
  connect(&m_clickerThread, &QThread::finished, worker, &QObject::deleteLater);
  connect(this, &AutoClicker::startClickingThread, worker, &ClickWorker::startClicking);
  connect(this, &AutoClicker::stopClickingThread, worker, &ClickWorker::stopClicking);
  connect(worker, &ClickWorker::statusChanged, this, [this](const bool running) -> void { setIsClicking(running); });
  m_clickerThread.start();

  // Validators are parented to this window, so Qt deletes them
  auto* hoursValidator = new QIntValidator(kMinClickTime, kMaxHours, this);
  // QIntValidator would still let 60-99 be typed, so match 0-59 by pattern
  auto* minsSecsValidator = new QRegularExpressionValidator(QRegularExpression("[0-5]?[0-9]"), this);
  auto* msValidator = new QIntValidator(kMinClickTime, kMaxMilliseconds, this);
  m_ui->hoursEdit->setValidator(hoursValidator);
  m_ui->minsEdit->setValidator(minsSecsValidator);
  m_ui->secsEdit->setValidator(minsSecsValidator);
  m_ui->msEdit->setValidator(msValidator);

  // The repeat count only applies to the "Repeat" option
  m_ui->repeatTimes->setEnabled(m_ui->repeatBtn->isChecked());
  connect(m_ui->repeatBtn, &QRadioButton::toggled, m_ui->repeatTimes, &QWidget::setEnabled);

  setIsClicking(false);
  connect(m_ui->startBtn, &QPushButton::clicked, this, &AutoClicker::startClicking);
  connect(m_ui->stopBtn, &QPushButton::clicked, this, &AutoClicker::stopClicking);
  setUpHotkey();
  setUpLocationPicker();
}

AutoClicker::~AutoClicker() {
  delete m_ui;
  m_clickerThread.quit();
  m_clickerThread.wait();
}

void AutoClicker::setIsClicking(const bool isClicking) {
  m_isClicking = isClicking;
  m_ui->startBtn->setDisabled(m_isClicking);
  m_ui->stopBtn->setDisabled(!m_isClicking);
  m_ui->pickLocationBtn->setDisabled(m_isClicking);
}

void AutoClicker::startClicking() {
  // Empty/invalid fields convert to 0
  const qint64 intervalMs = (m_ui->hoursEdit->text().toLongLong() * kMsPerHour) +
                            (m_ui->minsEdit->text().toLongLong() * kMsPerMinute) +
                            (m_ui->secsEdit->text().toLongLong() * kMsPerSecond) + m_ui->msEdit->text().toLongLong();
  if (intervalMs <= 0) {
    return;  // nothing to do for a zero interval
  }

  ClickSettings settings;
  settings.intervalMs = static_cast<int>(std::min<qint64>(intervalMs, std::numeric_limits<int>::max()));
  // Combo box items are ordered Left/Right and Single/Double
  settings.button = m_ui->mouseBtn->currentIndex() == 1 ? MouseButton::Right : MouseButton::Left;
  settings.type = m_ui->clickType->currentIndex() == 1 ? ClickType::Double : ClickType::Single;

  if (m_ui->repeatBtn->isChecked()) {
    settings.repeatCount = m_ui->repeatTimes->value();
  }

  if (m_ui->pickLocationRadio->isChecked()) {
    bool hasX{};
    bool hasY{};
    const QPoint position{m_ui->xCursorPos->text().toInt(&hasX), m_ui->yCursorPos->text().toInt(&hasY)};
    if (!hasX || !hasY) {
      statusBar()->showMessage(tr("Enter or pick both X and Y first"), kStatusMessageMs);
      return;
    }
    settings.position = position;
  }

  setIsClicking(true);
  emit startClickingThread(settings);
}

void AutoClicker::stopClicking() {
  setIsClicking(false);
  emit stopClickingThread();
}

void AutoClicker::toggleClicking() {
  // Don't start clicking on the picker's overlay
  if (m_locationPicker->isActive()) {
    return;
  }
  if (m_isClicking) {
    stopClicking();
  } else {
    startClicking();
  }
}

void AutoClicker::setUpHotkey() {
  auto* hotkey = GlobalHotkey::create(this);
  connect(hotkey, &GlobalHotkey::activated, this, &AutoClicker::toggleClicking);
  if (!hotkey->registerKey(kToggleKey)) {
    statusBar()->showMessage(tr("Couldn't register the %1 hotkey").arg(QKeySequence(kToggleKey).toString()));
  }
}

void AutoClicker::setUpLocationPicker() {
  // Negative values are valid for monitors left of or above the primary one
  auto* coordinateValidator = new QIntValidator(this);
  m_ui->xCursorPos->setValidator(coordinateValidator);
  m_ui->yCursorPos->setValidator(coordinateValidator);

  m_locationPicker = new LocationPicker(this);

  const auto restoreWindow = [this]() -> void {
    show();
    activateWindow();
  };

  connect(m_ui->pickLocationBtn, &QPushButton::clicked, this, [this]() -> void {
    hide();
    m_locationPicker->start();
  });
  connect(m_locationPicker, &LocationPicker::picked, this, [this, restoreWindow](const QPoint& position) -> void {
    m_ui->xCursorPos->setText(QString::number(position.x()));
    m_ui->yCursorPos->setText(QString::number(position.y()));
    m_ui->pickLocationRadio->setChecked(true);
    restoreWindow();
  });
  connect(m_locationPicker, &LocationPicker::cancelled, this, restoreWindow);
}
