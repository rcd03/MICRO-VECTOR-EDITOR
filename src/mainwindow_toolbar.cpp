#include "mainwindow.h"
#include <QToolBar>
#include <QColorDialog>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QFontComboBox>
#include <QLabel>

void MainWindow::CreateToolbar() {
  //  VERTICAL TOOLBAR (Left Side - Drawing Tools)
  QToolBar* left_toolbar = new QToolBar("Drawing Tools", this);
  addToolBar(Qt::LeftToolBarArea, left_toolbar);
  tool_action_group_ = new QActionGroup(this);
  auto AddTool = [&](const QString& name, ToolType type, const QString& shortcut) {
    QAction* action = new QAction(name, this);
    action->setCheckable(true);
    action->setData(static_cast<int>(type));
    if (!shortcut.isEmpty()) {
      action->setShortcut(QKeySequence(shortcut));
    }
    left_toolbar->addAction(action);
    tool_action_group_->addAction(action);
    return action;
  };

  AddTool("Select", ToolType::kSelection, "Ctrl+A");
  left_toolbar->addSeparator();
  AddTool("Rectangle", ToolType::kRect, "Ctrl+R");
  AddTool("Circle", ToolType::kCircle, "Ctrl+G");
  AddTool("Line", ToolType::kLine, "Ctrl+L");
  AddTool("Hexagon", ToolType::kHexagon, "Ctrl+H");
  AddTool("Freehand", ToolType::kFreehand, "Ctrl+F");
  left_toolbar->addSeparator();
  AddTool("Text", ToolType::kText, "Ctrl+T");
  connect(tool_action_group_, &QActionGroup::triggered, 
          this, &MainWindow::OnToolSelected);

  QToolBar* top_toolbar = new QToolBar("Properties", this);
  addToolBar(Qt::TopToolBarArea, top_toolbar);

  //Undo/Redo
  QAction* undo_action = new QAction("Undo", this);
  undo_action->setShortcut(QKeySequence::Undo);
  connect(undo_action, &QAction::triggered, this, [this]() { canvas_->Undo(); });
  top_toolbar->addAction(undo_action);

  QAction* redo_action = new QAction("Redo", this);
  redo_action->setShortcut(QKeySequence::Redo);
  connect(redo_action, &QAction::triggered, this, [this]() { canvas_->Redo(); });
  top_toolbar->addAction(redo_action);

  top_toolbar->addSeparator();

  // --- Cut / Copy / Paste / Delete ---
  QAction* cut_action = top_toolbar->addAction("Cut");
  cut_action->setShortcut(QKeySequence::Cut);
  connect(cut_action, &QAction::triggered, this, [this](){ canvas_->Cut(); });

  QAction* copy_action = top_toolbar->addAction("Copy");
  copy_action->setShortcut(QKeySequence::Copy);
  connect(copy_action, &QAction::triggered, this, [this](){ canvas_->Copy(); });

  QAction* paste_action = top_toolbar->addAction("Paste");
  paste_action->setShortcut(QKeySequence::Paste);
  connect(paste_action, &QAction::triggered, this, [this](){ canvas_->Paste(); });

  QAction* del_action = top_toolbar->addAction("Del");
  del_action->setShortcut(QKeySequence::Delete);
  connect(del_action, &QAction::triggered, this, [this](){ canvas_->DeleteSelection(); });

  top_toolbar->addSeparator();

  // --- Colors ---
  QAction* stroke_action = new QAction("Stroke Color", this);
  connect(stroke_action, &QAction::triggered, this, [this]() {
      QColor color = QColorDialog::getColor(Qt::black, this, "Select Stroke Color");
      if (color.isValid()) canvas_->SetCurrentStrokeColor(color.name().toStdString());
  });
  top_toolbar->addAction(stroke_action);

  QAction* fill_action = new QAction("Fill Color", this);
  connect(fill_action, &QAction::triggered, this, [this]() {
      QColor color = QColorDialog::getColor(Qt::white, this, "Select Fill Color");
      if (color.isValid()) canvas_->SetCurrentFillColor(color.name().toStdString());
  });
  top_toolbar->addAction(fill_action);

  top_toolbar->addSeparator();

  // --- Geometry Spinners (Doubles) ---
  top_toolbar->addWidget(new QLabel(" Width: ", this));
  QDoubleSpinBox* width_spin = new QDoubleSpinBox(this);
  width_spin->setRange(1.0, 50.0); 
  width_spin->setSingleStep(0.5);
  width_spin->setValue(2.0);     
  connect(width_spin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [this](double val) {
      canvas_->SetCurrentStrokeWidth(val);
  });
  top_toolbar->addWidget(width_spin);

  top_toolbar->addWidget(new QLabel(" Rx: ", this));
  QDoubleSpinBox* radius_spin = new QDoubleSpinBox(this);
  radius_spin->setRange(0.0, 100.0);
  radius_spin->setSingleStep(1.0);
  radius_spin->setValue(0.0);      
  connect(radius_spin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [this](double val) {
      canvas_->SetCurrentCornerRadius(val);
  });
  top_toolbar->addWidget(radius_spin);

  top_toolbar->addWidget(new QLabel(" Ry: ", this));
  QDoubleSpinBox* radius_spin_y = new QDoubleSpinBox(this);
  radius_spin_y->setRange(0.0, 100.0);
  radius_spin_y->setSingleStep(1.0);
  radius_spin_y->setValue(0.0);      
  connect(radius_spin_y, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [this](double val) {
      canvas_->SetCurrentCornerRadiusY(val);
  });
  top_toolbar->addWidget(radius_spin_y);

  top_toolbar->addSeparator();

  // --- Text Properties ---
  top_toolbar->addWidget(new QLabel(" Font: "));
  QFontComboBox* font_combo = new QFontComboBox(this);
  top_toolbar->addWidget(font_combo);
  connect(font_combo, &QFontComboBox::currentFontChanged, this, [this](const QFont& font) {
      canvas_->SetCurrentFontFamily(font.family().toStdString());
  });

  top_toolbar->addWidget(new QLabel(" Size: "));
  QSpinBox* font_size_spinner = new QSpinBox(this);
  font_size_spinner->setRange(8, 72); 
  font_size_spinner->setValue(16);    
  connect(font_size_spinner, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int size) {
      canvas_->SetCurrentFontSize(size);
  });
  top_toolbar->addWidget(font_size_spinner);
}
void MainWindow::OnToolSelected(QAction* action) {
  int tool_int = action->data().toInt();
  canvas_->SetTool(static_cast<ToolType>(tool_int));
}
