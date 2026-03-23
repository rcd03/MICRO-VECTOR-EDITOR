#include "canvas.h"
#include "command.h"
#include "rectangle.h"  // Now we can see RectShape!
#include "circle.h"
#include "straightline.h"
#include "hexagon.h"
#include "freehand.h"
#include "text.h"
double GetRadius(GraphicsObject* shape) {
    if (auto* rect = dynamic_cast<RectShape*>(shape)) {
        return rect->GetCornerRadius();
    }    return 0;
}
double GetRadiusY(GraphicsObject* shape) {
    if (auto* rect = dynamic_cast<RectShape*>(shape)) {
        return rect->GetCornerRadiusY();
    }    return 0;
}
void Canvas::SetCurrentStrokeColor(const string& color) {
  if (selected_shape_index_ != -1) {
     auto* shape = shapes_[selected_shape_index_].get();
     double r = GetRadius(shape);double ry = GetRadiusY(shape);
     auto cmd = make_unique<StyleCommand>(
        shape, shape->GetStrokeColor(), color,          // Stroke change
        shape->GetFillColor(), shape->GetFillColor(), // Fill unchanged
        shape->GetStrokeWidth(), shape->GetStrokeWidth() ,// Width unchanged
        r,r,ry,ry);
     PushCommand(std::move(cmd)); // This calls Redo() which applies the color
  }  current_stroke_color_ = color;
}
bool Canvas::HasShapes() const { return !shapes_.empty(); }
void Canvas::SetCurrentFillColor(const string& color) {
  if (selected_shape_index_ != -1) {
     auto* shape = shapes_[selected_shape_index_].get();
     double r = GetRadius(shape);double ry = GetRadiusY(shape);
     auto cmd = make_unique<StyleCommand>(
        shape, shape->GetStrokeColor(), shape->GetStrokeColor(),
        shape->GetFillColor(), color,//change 
        shape->GetStrokeWidth(), shape->GetStrokeWidth(),
        r, r,ry, ry);
     PushCommand(std::move(cmd));
  }current_fill_color_ = color;
}
void Canvas::SetCurrentStrokeWidth(double width) {
  if (selected_shape_index_ != -1) {
     auto* shape = shapes_[selected_shape_index_].get();
     double r = GetRadius(shape); 
     double ry = GetRadiusY(shape);
     auto cmd = make_unique<StyleCommand>(
        shape,shape->GetStrokeColor(), shape->GetStrokeColor(),// Change
        shape->GetFillColor(), shape->GetFillColor(), 
        shape->GetStrokeWidth(), width,
        r, r,ry, ry
     );
     PushCommand(std::move(cmd));
  }
  current_stroke_width_ = width;
}
void Canvas::SetCurrentCornerRadius(double radius) {
  if (selected_shape_index_ != -1) {
     auto* shape = shapes_[selected_shape_index_].get();    
     if (dynamic_cast<RectShape*>(shape)) {   //returns bool  // Only apply if it's actually a rectangle!
         double old_r = GetRadius(shape);   
         double ry = GetRadiusY(shape);   
         auto cmd = make_unique<StyleCommand>(
            shape, shape->GetStrokeColor(), shape->GetStrokeColor(),
            shape->GetFillColor(), shape->GetFillColor(),
            shape->GetStrokeWidth(), shape->GetStrokeWidth(),
            old_r, radius, ry, ry
         );
         PushCommand(std::move(cmd));}}
  current_corner_radius_ = radius;
}
void Canvas::SetCurrentCornerRadiusY(double radius) {
  if (selected_shape_index_ != -1) {
     auto* shape = shapes_[selected_shape_index_].get();    
     if (dynamic_cast<RectShape*>(shape)) {     // Only apply if it's actually a rectangle!
         double old_ry = GetRadiusY(shape);double rx = GetRadius(shape);   
         auto cmd = make_unique<StyleCommand>(
            shape, shape->GetStrokeColor(), shape->GetStrokeColor(),
            shape->GetFillColor(), shape->GetFillColor(),
            shape->GetStrokeWidth(), shape->GetStrokeWidth(),
            rx,rx,old_ry, radius);
         PushCommand(std::move(cmd));}}
  current_corner_radius_y_ = radius;
}
void Canvas::SetCurrentFontSize(int size) {
  current_font_size_ = size;
  if (selected_shape_index_ != -1) {
    if (auto* text_shape = dynamic_cast<TextShape*>(shapes_[selected_shape_index_].get())) {
        text_shape->SetFontSize(size);
        update();
    }}}
void Canvas::SetCurrentFontFamily(const std::string& family) {
  current_font_family_ = family; 
  if (selected_shape_index_ != -1) {
    if (auto* text_shape = dynamic_cast<TextShape*>(shapes_[selected_shape_index_].get())) {
        text_shape->SetFontFamily(family);
        update();
    }}}
