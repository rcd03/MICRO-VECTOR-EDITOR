#include "command.h"
#include "canvas.h"      // Now we can see Canvas methods!
#include "rectangle.h"  // Now we can see RectShape!

//AddShapeCommand 
AddShapeCommand::AddShapeCommand(Canvas* canvas, unique_ptr<GraphicsObject> shape)
    : canvas_(canvas), shape_(std::move(shape)) {}

void AddShapeCommand::Redo() {
    // Now safe because we included canvas.h
    canvas_->AddShape(std::move(shape_)); 
}

void AddShapeCommand::Undo() {
    shape_ = canvas_->PopLastShape(); 
}

// MoveShapeCommand
MoveShapeCommand::MoveShapeCommand(GraphicsObject* shape, double dx, double dy)
    : shape_(shape), dx_(dx), dy_(dy) {}

void MoveShapeCommand::Redo() { 
    shape_->Move(dx_, dy_); 
}

void MoveShapeCommand::Undo() { 
    shape_->Move(-dx_, -dy_); 
}

// StyleCommand 
StyleCommand::StyleCommand(GraphicsObject* shape, 
                           string old_s, string new_s,
                           string old_f, string new_f,
                           double old_w, double new_w,
                           double old_r, double new_r,
                           double old_ry, double new_ry)
    : shape_(shape), 
      old_stroke_(old_s), new_stroke_(new_s),
      old_fill_(old_f), new_fill_(new_f),
      old_width_(old_w), new_width_(new_w),
      old_radius_(old_r), new_radius_(new_r),
      old_radius_y_(old_ry), new_radius_y_(new_ry) {}

void StyleCommand::Redo() { 
    Apply(new_stroke_, new_fill_, new_width_, new_radius_, new_radius_y_); 
}

void StyleCommand::Undo() { 
    Apply(old_stroke_, old_fill_, old_width_, old_radius_, old_radius_y_); 
}

void StyleCommand::Apply(string s, string f, double w, double rx,double ry) {
    shape_->SetStrokeColor(s);
    shape_->SetFillColor(f);
    shape_->SetStrokeWidth(w);
    
    // Now safe because we included rect_shape.h
    if (auto* rect = dynamic_cast<RectShape*>(shape_)) {
        rect->SetCornerRadii(rx, ry);
    }
}

DeleteCommand::DeleteCommand(Canvas* canvas, unique_ptr<GraphicsObject> shape, int index)
    : canvas_(canvas), shape_(std::move(shape)), index_(index) {}
void DeleteCommand::Redo() {
    // Remove the shape from the canvas and store it in this command
    if(!shape_)shape_ = canvas_->RemoveShapeAtIndex(index_); 
}
void DeleteCommand::Undo() {
    // Add the shape back to the canvas at the same index
    if (shape_) {
        canvas_->InsertShapeAtIndex(index_, std::move(shape_)); //this moves the ownership to the canvass, 
        //now if redo called for this command next time , we wond have the shapes here, so it becomes nullptr
    }
}// 5. Command for Resizing a Shape
ResizeCommand::ResizeCommand(GraphicsObject* shape, int handle_index, 
                             double start_x, double start_y, 
                             double end_x, double end_y)
    : shape_(shape), handle_index_(handle_index),
      start_x_(start_x), start_y_(start_y),
      end_x_(end_x), end_y_(end_y) {}

void ResizeCommand::Redo() {
    // Fast-forward to where the user dropped the handle
    shape_->MoveHandle(handle_index_, end_x_, end_y_);
}void ResizeCommand::Undo() {
    // Rewind back to where the user originally grabbed the handle
    shape_->MoveHandle(handle_index_, start_x_, start_y_);
}