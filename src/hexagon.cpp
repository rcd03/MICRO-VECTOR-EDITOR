#include "hexagon.h"
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QPolygonF> 
#include <QPointF>
#include <QColor>
#include <sstream>
#include <cmath>
HexagonShape::HexagonShape(double cx, double cy, double vx, double vy)
    : cx_(cx), cy_(cy), vx_(vx), vy_(vy) {}
unique_ptr<GraphicsObject> HexagonShape::Clone() const {
  return make_unique<HexagonShape>(*this);
}
void HexagonShape::Draw(QPainter* painter) const {
  QPen pen(QColor(QString::fromStdString(stroke_color_)));
  pen.setWidth(stroke_width_);
  painter->setPen(pen);

  if (fill_color_ == "none") {
    painter->setBrush(Qt::NoBrush);
  } else {
    painter->setBrush(QColor(QString::fromStdString(fill_color_)));
  }

  // Calculate Radius and Base Angle from the vertex position
  double dx = vx_ - cx_;
  double dy = vy_ - cy_;
  double radius = sqrt(dx * dx + dy * dy);
  double start_angle = atan2(dy, dx); // Current rotation

  // Generate the 6 points
  QPolygonF polygon;
  for (int i = 0; i < 6; ++i) {
    // 60 degrees = PI / 3 radians
    double theta = start_angle + i * (M_PI / 3.0);
    double px = cx_ + radius * cos(theta);
    double py = cy_ + radius * sin(theta);
    polygon << QPointF(px, py);
  }

  painter->drawPolygon(polygon);
}
double DistSqhx(double x1, double y1, double x2, double y2) {
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
}
void HexagonShape::Move(double dx, double dy) {
  cx_ += dx;
  cy_ += dy;
  vx_ += dx;
  vy_ += dy;
}
void HexagonShape::DrawHandles(QPainter* painter) const {
  // Draw a handle at the vertex for resizing
  GraphicsObject::DrawHandle(painter, vx_, vy_);
  GraphicsObject::DrawHandle(painter, cx_, cy_);
}
int HexagonShape::GetHandleAt(double x, double y) const {
  double handle_size = 4.0; // Handle hitbox size
  if (DistSqhx(x, y, vx_, vy_) < handle_size * handle_size) return 0; // Vertex handle
  if (DistSqhx(x, y, cx_, cy_) < handle_size * handle_size) return 1; // Center handle
  return -1; // No handle
}
void HexagonShape::MoveHandle(int handle_index, double x, double y) {
  if (handle_index == 0) {
    // Move vertex, keep center fixed
    vx_ = x;
    vy_ = y;
  } else if (handle_index == 1) {
    // Move center, keep vertex offset the same
    double dx = x - cx_,dy = y - cy_;
    cx_ = x;cy_ = y;
    vx_ += dx;vy_ += dy;
  }
}
std::string HexagonShape::ToSvg() const {
    std::stringstream ss;
    double dx = vx_ - cx_;
    double dy = vy_ - cy_;
    double radius = std::sqrt(dx * dx + dy * dy);
    double start_angle = std::atan2(dy, dx);
    ss << "<polygon class=\"hexagon\" "
       << "cx=\"" << cx_ << "\" cy=\"" << cy_ 
       << "\" vx=\"" << vx_ << "\" vy=\"" << vy_ << "\" "
       << "points=\"";
    for (int i = 0; i < 6; ++i) {
        double angle = start_angle + (i * M_PI / 3.0); 
        double px = cx_ + radius * std::cos(angle), py = cy_ + radius * std::sin(angle);
        ss << px << "," << py;
        if (i < 5) ss << " "; // Add a space between points
    }    ss << "\" stroke=\"" << stroke_color_ << "\" "
       << "stroke-width=\"" << stroke_width_ << "\" "
       << "fill=\"" << fill_color_ << "\" />";
    return ss.str();}
bool HexagonShape::Contains(double x, double y) const {
  double dx = vx_ - cx_;
  double dy = vy_ - cy_;
  double radius_sq = dx*dx + dy*dy;
  double dist_sq = (x - cx_) * (x - cx_) + (y - cy_) * (y - cy_);
  return dist_sq <= radius_sq;}