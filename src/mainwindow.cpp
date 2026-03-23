#include "mainwindow.h"
#include <QToolBar>
#include <QAction>
#include <QColorDialog>
#include <QSpinBox>//gives a number spinner widget
#include <QLabel>
#include <QDoubleSpinBox>
#include <QFontComboBox>
#include <QLabel>
#include <QMenuBar>
#include <QFileDialog>
#include <QMessageBox>
MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
  // 1. Create the Canvas
  canvas_ = new Canvas(this);
  setCentralWidget(canvas_);

  // 2. Setup Toolbar
  CreateToolbar();
  CreateMenuBar();
  // 3. Window Settings
  setWindowTitle("Micro-Vector Editor");
  resize(1024, 768);
}

MainWindow::~MainWindow() {}


