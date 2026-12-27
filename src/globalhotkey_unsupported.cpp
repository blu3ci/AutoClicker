// Fallback for platforms without a backend yet
#include "globalhotkey.h"

namespace {

class UnsupportedGlobalHotkey final : public GlobalHotkey {
 public:
  explicit UnsupportedGlobalHotkey(QObject* parent) : GlobalHotkey(parent) {}

  bool registerKey(Qt::Key /*key*/) override { return false; }
  void unregisterKey() override {}
};

}  // namespace

GlobalHotkey* GlobalHotkey::create(QObject* parent) { return new UnsupportedGlobalHotkey(parent); }
