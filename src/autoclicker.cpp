//
// Created by madad on 12/24/2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_AutoClicker.h" resolved

#include "autoclicker.h"

#include "ui_AutoClicker.h"

AutoClicker::AutoClicker(QWidget* parent) : QMainWindow(parent), ui(new Ui::AutoClicker) { ui->setupUi(this); }

AutoClicker::~AutoClicker() { delete ui; }
