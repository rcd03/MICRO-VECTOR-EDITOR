#include "canvas.h"
#include "command.h"
#include "rectangle.h" // + other shape headers
#include "circle.h"
#include "straightline.h"
#include "hexagon.h"
#include "freehand.h"
#include "text.h"
#include <QMouseEvent>
#include <cmath>

void Canvas::mousePressEvent(QMouseEvent* event) {
  if (event->button() != Qt::LeftButton) return;
  // HANDLE FINISHING PREVIOUS TEXT ---
  // (If you were typing, and clicked somewhere else, save the text!)
  if (interaction_mode_ == InteractionMode::kTyping && temp_shape_) {
      // Changed to safe dynamic_cast instead of static_cast
      if (auto* txt = dynamic_cast<TextShape*>(temp_shape_.get())) {
          if (!txt->GetText().empty()) {
              auto cmd = make_unique<AddShapeCommand>(this, std::move(temp_shape_));
              PushCommand(std::move(cmd));
          }
      }
      temp_shape_ = nullptr;
      interaction_mode_ = InteractionMode::kIdle;
  }
  // --- 2. RECORD STARTING POSITION ---
  start_point_ = event->pos();
  last_mouse_pos_ = event->pos();
  // --- 3. SELECTION TOOL LOGIC ---
  if (current_tool_ == ToolType::kSelection) {
      // 1. CHECK HANDLES FIRST (Resizing)
      if (selected_shape_index_ != -1 && selected_shape_index_ < shapes_.size()) {
          int handle = shapes_[selected_shape_index_]->GetHandleAt(start_point_.x(), start_point_.y());
          if (handle != -1) {
              interaction_mode_ = InteractionMode::kResizing;
              drag_handle_index_ = handle;
              return;
          }
      }
      // 2. CHECK BODIES (Moving/Selecting)
      bool hit_body = false;
      for (int i = shapes_.size() - 1; i >= 0; --i) {
          if (shapes_[i]->Contains(start_point_.x(), start_point_.y())) {
              selected_shape_index_ = i;
              interaction_mode_ = InteractionMode::kMoving;
              hit_body = true;
              update();
              return;
          }
      }
      // CLICKED EMPTY SPACE (Deselect)
      if (!hit_body) {
          selected_shape_index_ = -1;
          interaction_mode_ = InteractionMode::kIdle;
          update();
      }
      return;
  }
  // If we reach here, we are definitely not using the Selection Tool.
  drag_handle_index_ = -1; 
  selected_shape_index_ = -1; 
  update(); // Clear selection boxes visually
  //TEXT TOOL LOGIC 
  if (current_tool_ == ToolType::kText) {
      this->setFocus(); // CRITICAL: Force canvas to listen to the keyboard!
      interaction_mode_ = InteractionMode::kTyping;
      is_drawing_ = false; // We type, we don't drag-draw
      temp_shape_ = make_unique<TextShape>(start_point_.x(), start_point_.y());
      if (auto* txt = dynamic_cast<TextShape*>(temp_shape_.get())) {
          txt->SetFontSize(current_font_size_);
          txt->SetFontFamily(current_font_family_);
          txt->SetStrokeColor(current_stroke_color_); // Add color support!
      }
      return; 
  }
  // FREEHAND TOOL LOGIC ---
  if (current_tool_ == ToolType::kFreehand) {
      interaction_mode_ = InteractionMode::kDrawing;
      is_drawing_ = true;
      
      auto freehand = make_unique<FreehandShape>();
      freehand->SetStrokeColor(current_stroke_color_);
      freehand->SetStrokeWidth(current_stroke_width_); 
      freehand->AddPoint(start_point_.x(), start_point_.y());
      temp_shape_ = std::move(freehand);
      return;
  }
  interaction_mode_ = InteractionMode::kDrawing;
  is_drawing_ = true;
}