#include "rectangle.h"
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QRectF>
#include <QColor>
#include <sstream>
RectShape::RectShape(double x, double y, double width, double height)
    : x_(x), y_(y), width_(width), height_(height), rx_(0), ry_(0) {}
unique_ptr<GraphicsObject>RectShape::Clone()const {
  return make_unique<RectShape>(*this);
}
bool RectShape::Contains(double x, double y) const {
  double left = min(x_, x_ + width_);
  double right = max(x_, x_ + width_);
  double top = min(y_, y_ + height_);
  double bottom = max(y_, y_ + height_);
  return (x >= left && x <= right && y >= top && y <= bottom);
}
void RectShape::SetCornerRadii(double rx, double ry) {
    if (rx > 0.0 && ry == 0.0) ry = rx;
    if (ry > 0.0 && rx == 0.0) rx = ry;
    rx_ = rx;
    ry_ = ry;
}
  double RectShape::GetCornerRadius(){
    return rx_;
  }
  double RectShape::GetCornerRadiusY(){
    return ry_;
  }
void RectShape::Draw(QPainter* painter) const {
    // Setup Pen (Boundary)
    QPen pen(QColor(QString::fromStdString(stroke_color_)));
    pen.setWidth(stroke_width_);
    painter->setPen(pen);

    // Setup Brush (Interior)
    if (fill_color_ == "none") {
        painter->setBrush(Qt::NoBrush);
    } else {
        painter->setBrush(QColor(QString::fromStdString(fill_color_)));
    }
    painter->drawRoundedRect(QRectF(x_, y_, width_, height_), rx_,  ry_);
}
void RectShape::Move(double dx, double dy) {
  x_ += dx; y_ += dy;
}
void RectShape::DrawHandles(QPainter* painter) const {
  // 0:TopLeft, 1:TopRight, 2:BotRight, 3:BotLeft
  DrawHandle(painter, x_, y_); 
  DrawHandle(painter, x_ + width_, y_);
  DrawHandle(painter, x_ + width_, y_ + height_);
  DrawHandle(painter, x_, y_ + height_);
}
int RectShape::GetHandleAt(double x, double y) const {
  double hw = 8.0; // Hit width threshold
  if (abs(x - x_) < hw && abs(y - y_) < hw) return 0;
  if (abs(x - (x_+width_)) < hw && abs(y - y_) < hw) return 1;
  if (abs(x - (x_+width_)) < hw && abs(y - (y_+height_)) < hw) return 2;
  if (abs(x - x_) < hw && abs(y - (y_+height_)) < hw) return 3;
  return -1;
}
void RectShape::MoveHandle(int index, double mx, double my) {
  double current_right = x_ + width_;
  double current_bottom = y_ + height_;
  switch(index) {
    case 0: // Top Left
      width_ = current_right - mx; 
      height_ = current_bottom - my;
      x_ = mx; y_ = my; break;
    case 1: // Top Right
      width_ = mx - x_; 
      height_ = current_bottom - my;
      y_ = my; break;
    case 2: // Bot Right
      width_ = mx - x_; 
      height_ = my - y_; break;
    case 3: // Bot Left
      width_ = current_right - mx; 
      height_ = my - y_;
      x_ = mx; break;
  }
}

string RectShape::ToSvg() const {
  double svg_x = min(x_, x_ + width_);
  double svg_y = min(y_, y_ + height_);
  double svg_w = abs(width_);
  double svg_h = abs(height_);
  stringstream ss;
  // In SVG, if you only provide "rx", it automatically applies it to "ry" too!
  ss << "<rect x=\"" << svg_x << "\" y=\"" << svg_y << "\" "
     << "width=\"" << svg_w << "\" height=\"" << svg_h << "\" "
     << "rx=\"" << rx_ << "\" ry=\"" << ry_ << "\" "
     << "stroke=\"" << stroke_color_ << "\" "
     << "stroke-width=\"" << stroke_width_ << "\" "
     << "fill=\"" << fill_color_ << "\" />";
  return ss.str();
}