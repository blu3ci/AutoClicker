#include "autoclicker.h"

#include <QCloseEvent>
#include <QIntValidator>
#include <QMessageBox>
#include <QRegularExpressionValidator>
#include <QStatusBar>
#include <algorithm>
#include <iostream>
#include <limits>

#include "clickworker.h"
#include "hotkeycapturedialog.h"
#include "locationpicker.h"
#include "settingsstore.h"
#include "ui_AutoClicker.h"

namespace {
constexpr qint64 kMsPerSecond{1000};
constexpr qint64 kMsPerMinute{60 * kMsPerSecond};
constexpr qint64 kMsPerHour{60 * kMsPerMinute};
constexpr int kMinClickTime{0};
constexpr int kMaxMinsSecs{59};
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
  connect(m_ui->helpBtn, &QPushButton::clicked, this, &AutoClicker::showHelp);
  connect(m_ui->startBtn, &QPushButton::clicked, this, &AutoClicker::startClicking);
  connect(m_ui->stopBtn, &QPushButton::clicked, this, &AutoClicker::stopClicking);
  loadAppState();  // before setUpHotkey() so the saved key is registered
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
  // Rebinding releases the hotkey, so it must not happen while clicking
  m_ui->hotkeysBtn->setDisabled(m_isClicking);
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

void AutoClicker::showHelp() {
  const QString hotkey = QKeySequence(m_hotkeyBinding.key).toString(QKeySequence::NativeText).toHtmlEscaped();

  // Name, version and creator come from the CMake definitions set in main()
  const QString header = tr("<h3>%1</h3><p>Version %2<br>Created by %3</p>")
                             .arg(QCoreApplication::applicationName(), QCoreApplication::applicationVersion(),
                                  QCoreApplication::organizationName());
  const QString options =
      tr("<ul>"
         "<li><b>Click interval:</b> the time between clicks. It must be more than zero.</li>"
         "<li><b>Mouse button:</b> click with the left or right button.</li>"
         "<li><b>Click type:</b> single or double clicks.</li>"
         "<li><b>Click repeat:</b> stop after a number of clicks (a double click counts once), "
         "or repeat until stopped.</li>"
         "<li><b>Cursor position:</b> click wherever the cursor is, or at a fixed X and Y.</li>"
         "<li><b>Pick location:</b> choose X and Y by clicking on the screen. Esc cancels.</li>"
         "<li><b>Start / Stop (%1):</b> the hotkey also works while this window isn't focused.</li>"
         "<li><b>Hotkey setting:</b> press a new key to use as the hotkey. Esc cancels.</li>"
         "</ul><p>Your settings are saved when you close the window.</p>")
          .arg(hotkey);

  QMessageBox::about(this, tr("Help"), header + options);
}

void AutoClicker::setUpHotkey() {
  m_hotkey = GlobalHotkey::create(this);
  connect(m_hotkey, &GlobalHotkey::activated, this, &AutoClicker::toggleClicking);
  connect(m_ui->hotkeysBtn, &QPushButton::clicked, this, &AutoClicker::changeHotkey);
  applyHotkey(m_hotkeyBinding);
  showHotkeyOnButtons();
}

void AutoClicker::changeHotkey() {
  // Release the current key so that pressing it reaches the dialog
  m_hotkey->unregisterKey();

  HotkeyCaptureDialog dialog(this);
  const bool accepted = dialog.exec() == QDialog::Accepted && dialog.binding();
  if (accepted && applyHotkey(*dialog.binding())) {
    m_hotkeyBinding = *dialog.binding();
    showHotkeyOnButtons();
    saveAppState();  // now, in case the app never closes cleanly
    return;
  }

  // Cancelled or unavailable, so go back to the previous key
  applyHotkey(m_hotkeyBinding);
}

bool AutoClicker::applyHotkey(const HotkeyBinding& binding) {
  if (m_hotkey->registerKey(binding)) {
    return true;
  }
  const QString name = QKeySequence(binding.key).toString(QKeySequence::NativeText);
  statusBar()->showMessage(tr("Couldn't register the %1 hotkey").arg(name), kStatusMessageMs);
  return false;
}

void AutoClicker::showHotkeyOnButtons() {
  QString name = QKeySequence(m_hotkeyBinding.key).toString(QKeySequence::NativeText);
  name.replace("&", "&&");  // a lone & would be read as a button mnemonic
  m_ui->startBtn->setText(tr("Start (%1)").arg(name));
  m_ui->stopBtn->setText(tr("Stop (%1)").arg(name));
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

void AutoClicker::closeEvent(QCloseEvent* event) {
  saveAppState();
  QMainWindow::closeEvent(event);
}

void AutoClicker::loadAppState() {
  const AppState state = SettingsStore::load();

  // setText() bypasses the validators, so clamp to the same ranges here
  m_ui->hoursEdit->setText(QString::number(std::clamp(state.hours, kMinClickTime, kMaxHours)));
  m_ui->minsEdit->setText(QString::number(std::clamp(state.mins, kMinClickTime, kMaxMinsSecs)));
  m_ui->secsEdit->setText(QString::number(std::clamp(state.secs, kMinClickTime, kMaxMinsSecs)));
  m_ui->msEdit->setText(QString::number(std::clamp(state.ms, kMinClickTime, kMaxMilliseconds)));

  m_ui->mouseBtn->setCurrentIndex(state.button == MouseButton::Right ? 1 : 0);
  m_ui->clickType->setCurrentIndex(state.type == ClickType::Double ? 1 : 0);

  (state.repeatForever ? m_ui->repeatIndefBtn : m_ui->repeatBtn)->setChecked(true);
  m_ui->repeatTimes->setValue(state.repeatCount);  // the spin box clamps this

  (state.usePickedPosition ? m_ui->pickLocationRadio : m_ui->currLocationRadio)->setChecked(true);
  // Leave a field empty rather than show something that isn't a number
  const auto coordinate = [](const QString& text) -> QString {
    bool isNumber{};
    const int value = text.toInt(&isNumber);
    return isNumber ? QString::number(value) : QString{};
  };
  m_ui->xCursorPos->setText(coordinate(state.x));
  m_ui->yCursorPos->setText(coordinate(state.y));

  m_hotkeyBinding = state.hotkey;
}

void AutoClicker::saveAppState() const {
  AppState state;
  state.hours = m_ui->hoursEdit->text().toInt();
  state.mins = m_ui->minsEdit->text().toInt();
  state.secs = m_ui->secsEdit->text().toInt();
  state.ms = m_ui->msEdit->text().toInt();
  state.button = m_ui->mouseBtn->currentIndex() == 1 ? MouseButton::Right : MouseButton::Left;
  state.type = m_ui->clickType->currentIndex() == 1 ? ClickType::Double : ClickType::Single;
  state.repeatForever = m_ui->repeatIndefBtn->isChecked();
  state.repeatCount = m_ui->repeatTimes->value();
  state.usePickedPosition = m_ui->pickLocationRadio->isChecked();
  state.x = m_ui->xCursorPos->text();
  state.y = m_ui->yCursorPos->text();
  state.hotkey = m_hotkeyBinding;
  SettingsStore::save(state);
}
