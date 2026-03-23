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


void Canvas::mouseReleaseEvent(QMouseEvent* event) {
  if (event->button() != Qt::LeftButton) return;

  // --- CASE 1: FINISHED DRAWING (Add Shape) ---
  if (is_drawing_ && temp_shape_) {
     // 1. Create the command
     auto cmd = make_unique<AddShapeCommand>(this, std::move(temp_shape_));
     
     // 2. Push AND Execute (This triggers the push_back)
     PushCommand(std::move(cmd)); 
     
     temp_shape_ = nullptr;
  }
  
  // --- CASE 2: FINISHED DRAGGING (Move Shape) ---
  else if (interaction_mode_ == InteractionMode::kMoving && selected_shape_index_ != -1) {
     double total_dx = event->pos().x() - start_point_.x();
     double total_dy = event->pos().y() - start_point_.y();
     
     // Only record if we actually moved
     if (abs(total_dx) > 0 || abs(total_dy) > 0) {
        auto cmd = make_unique<MoveShapeCommand>(
            shapes_[selected_shape_index_].get(), total_dx, total_dy);
            
        // CRITICAL FIX: Do NOT call PushCommand()!
        // PushCommand calls Redo(), which would move the shape AGAIN.
        // We just save the command directly to the Undo stack.
        undo_stack_.push_back(std::move(cmd));
        redo_stack_.clear();
     }
  }
  else if(interaction_mode_ == InteractionMode::kResizing && selected_shape_index_ != -1) {
      // For resizing, we would need to calculate the change in size and create a ResizeCommand.
      // This is a bit more complex because it depends on the shape type and which handle was dragged.
      // You can implement this logic similarly to MoveShapeCommand, but it will require more information about the original size and the new size after dragging the handle.
    auto cmd=make_unique<ResizeCommand>(
        shapes_[selected_shape_index_].get(), 
        drag_handle_index_, 
        start_point_.x(), start_point_.y(), // You might want to pass original size/position instead
        event->pos().x(), event->pos().y()  // And new size/position after dragging
    );
    undo_stack_.push_back(std::move(cmd));
    redo_stack_.clear();
    }  
      // --- CASE 3: FINISHED RESIZING ---
  // (You can implement ResizeCommand similarly later)

  // Reset Logic
  else if (interaction_mode_==InteractionMode::kTyping) {is_drawing_ = false;
    return;//very important to retain it
      // This case is actually handled in keyPressEvent when you press Enter or Escape, so we don't need to do anything here.
  }
  interaction_mode_ = InteractionMode::kIdle;
  is_drawing_ = false;
  update();
}