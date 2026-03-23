#include "command.h"
#include "canvas.h"
#include <QPainter>
#include <cmath>
#include <algorithm>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
Canvas::Canvas(QWidget* parent) 
    : QWidget(parent), 
      current_tool_(ToolType::kRect), 
      is_drawing_(false),
      current_stroke_color_("#000000"), // Default black hex
      current_fill_color_("none") ,
      current_stroke_width_(2.0),
      selected_shape_index_(-1),
      drag_handle_index_(-1),
      current_font_size_(16),
      current_font_family_("Arial"),
      last_mouse_pos_(0, 0),
      start_point_(0, 0),
      interaction_mode_(kIdle),
      current_corner_radius_y_(0.0),
      current_corner_radius_(0.0) { 
  setBackgroundRole(QPalette::Base);
  setAutoFillBackground(true);    // Default no fill
  setFocusPolicy(Qt::StrongFocus);
}
Canvas::~Canvas() {}
void Canvas::SetTool(ToolType tool) {
  current_tool_ = tool;
}
void Canvas::Clear() {
  shapes_.clear();
  undo_stack_.clear();
  redo_stack_.clear();
  selected_shape_index_ = -1;
  drag_handle_index_ = -1;
  temp_shape_ = nullptr;
  interaction_mode_ = InteractionMode::kIdle;
  is_drawing_ = false;
  update(); // Force a redraw so it goes blank
}
void Canvas::AddShape(unique_ptr<GraphicsObject> shape) {//explicitly add a shape to the canvas, useful for loading from SVG files
  shapes_.push_back(std::move(shape));
  update();
}
void Canvas::paintEvent(QPaintEvent* event) {
  QPainter painter(this);
  painter.setRenderHint(QPainter::Antialiasing);
  for (int i = 0; i < shapes_.size(); ++i) {  //Draw all finished shapes
      shapes_[i]->Draw(&painter);
      // Draw handles if this shape is selected
      if (i == selected_shape_index_) {
          shapes_[i]->DrawHandles(&painter);
      }
  }
  if (temp_shape_ && (is_drawing_ || interaction_mode_ == InteractionMode::kTyping)) {// Draw the temporary shape if we are dragging OR typing
      temp_shape_->Draw(&painter);
      if (interaction_mode_ == InteractionMode::kTyping) {
          temp_shape_->DrawHandles(&painter); 
      }
  }
}
unique_ptr<GraphicsObject> Canvas::PopLastShape() {
  if (shapes_.empty()) return nullptr;
  unique_ptr<GraphicsObject> s = std::move(shapes_.back());
  shapes_.pop_back();
  update();
  return s;
}
void Canvas::PushCommand(unique_ptr<Command> cmd) {
  cmd->Redo(); // Execute it immediately
  undo_stack_.push_back(std::move(cmd));
  redo_stack_.clear(); // Clear redo history on new action
  update();
}
void Canvas::Undo() {
  if (undo_stack_.empty()) return;
  undo_stack_.back()->Undo();
  redo_stack_.push_back(std::move(undo_stack_.back()));
  undo_stack_.pop_back();
  update();
}
void Canvas::Redo() {
  if (redo_stack_.empty()) return;
  redo_stack_.back()->Redo();
  undo_stack_.push_back(std::move(redo_stack_.back()));
  redo_stack_.pop_back();
  update();
}
