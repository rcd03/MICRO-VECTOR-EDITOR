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


void Canvas::mouseMoveEvent(QMouseEvent* event) {
  QPoint current = event->pos();
  if (interaction_mode_ == InteractionMode::kMoving && selected_shape_index_ != -1) {
      double dx = current.x() - last_mouse_pos_.x();
      double dy = current.y() - last_mouse_pos_.y();
      shapes_[selected_shape_index_]->Move(dx, dy);
      last_mouse_pos_ = current;
      update();
      return;
  }

  if (interaction_mode_ == InteractionMode::kResizing && selected_shape_index_ != -1) {
      shapes_[selected_shape_index_]->MoveHandle(drag_handle_index_, current.x(), current.y());
      update();
      return;
  }
    if (!is_drawing_) return;

  // Calculate generic bounding box
  double min_x = min(start_point_.x(), current.x());
  double min_y = min(start_point_.y(), current.y());
  double width = abs(current.x() - start_point_.x());
  double height = abs(current.y() - start_point_.y());
  // Re-create the shape based on the new mouse position
  switch (current_tool_) {
    case ToolType::kRect: {
      auto rect = make_unique<RectShape>(min_x, min_y, width, height);
      
      // Pass BOTH radii from your current toolbar settings!
      rect->SetCornerRadii(current_corner_radius_, current_corner_radius_y_);
      
      temp_shape_ = std::move(rect);
      break;
    }
    case ToolType::kCircle: {
      double r = sqrt(pow(current.x() - start_point_.x(), 2) + 
                           pow(current.y() - start_point_.y(), 2));
      temp_shape_ = make_unique<CircleShape>(start_point_.x(), start_point_.y(), r);
      break;
    }
    case ToolType::kLine:
      temp_shape_ = make_unique<LineShape>(start_point_.x(), start_point_.y(), 
                                                current.x(), current.y());
      break;
    case ToolType::kHexagon: {
      // Pass Start (Center) and Current (Vertex) directly
      temp_shape_ = make_unique<HexagonShape>(
          start_point_.x(), start_point_.y(), // Center
          current.x(), current.y()            // Vertex (Handle)
      );
      break;
    }
    case ToolType::kFreehand:
      if (auto* ptr = dynamic_cast<FreehandShape*>(temp_shape_.get())) {
        ptr->AddPoint(current.x(), current.y());
      }
      break;
    default:
      break; }
  // Set default styles for the preview
  // Set default styles from our palette variables
  if (temp_shape_ && current_tool_ != ToolType::kFreehand) {
    temp_shape_->SetStrokeColor(current_stroke_color_);
    temp_shape_->SetStrokeWidth(current_stroke_width_); // <--- Set stroke width for preview
    // Apply fill only to closed shapes
    if (current_tool_ == ToolType::kRect || 
        current_tool_ == ToolType::kHexagon || 
        current_tool_ == ToolType::kCircle) {
         temp_shape_->SetFillColor(current_fill_color_); 
    }
  }
  update(); // Trigger repaint
}
