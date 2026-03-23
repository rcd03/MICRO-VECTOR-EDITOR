#include "straightline.h"
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QRectF>
#include <QPolygonF>
#include <sstream>

LineShape::LineShape(double x1, double y1, double x2, double y2)
    : x1_(x1), y1_(y1), x2_(x2), y2_(y2) {}
unique_ptr<GraphicsObject> LineShape::Clone() const {
    return make_unique<LineShape>(*this);
}
void LineShape::Draw(QPainter* painter) const {
    QPen pen(QColor(QString::fromStdString(stroke_color_)));
    pen.setWidth(stroke_width_);
    painter->setPen(pen);
    
    // Lines don't have a fill color, so no brush needed
    painter->setBrush(Qt::NoBrush);

    painter->drawLine(QLineF(x1_, y1_, x2_, y2_));
}
// Helper: Square of distance between two points
double DistSql(double x1, double y1, double x2, double y2) {
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
}

bool LineShape::Contains(double x, double y) const {
    double kTolerance = max(5.0, this->GetStrokeWidth() / 2.0); // 5 pixels "grab" distance

    // 1. Calculate length squared of the line segment
    double l2 = DistSql(x1_, y1_, x2_, y2_);
    if (l2 == 0) return DistSql(x, y, x1_, y1_) < kTolerance * kTolerance;

    // 2. Project point onto the line (parameter t)
    // t = dot(P-A, B-A) / |B-A|^2
    double t = ((x - x1_) * (x2_ - x1_) + (y - y1_) * (y2_ - y1_)) / l2;

    // 3. Clamp t to the segment [0, 1]
    t = max(0.0, min(1.0, t));

    // 4. Find the closest point on the segment
    double proj_x = x1_ + t * (x2_ - x1_);
    double proj_y = y1_ + t * (y2_ - y1_);

    // 5. Check distance
    return DistSql(x, y, proj_x, proj_y) <= kTolerance * kTolerance;
}
void LineShape::Move(double dx, double dy) {
  x1_ += dx; y1_ += dy;
  x2_ += dx; y2_ += dy;
}

void LineShape::DrawHandles(QPainter* painter) const {
  DrawHandle(painter, x1_, y1_); // Handle 0
  DrawHandle(painter, x2_, y2_); // Handle 1
}

int LineShape::GetHandleAt(double x, double y) const {
  // Check if click is near P1 (Handle 0)
  double rw=max((this->GetStrokeWidth())/2.0, 4.0); // Handle hitbox size based on stroke width
  if ((x - x1_)*(x - x1_) + (y - y1_)*(y - y1_) < rw*rw) return 0;
  // Check if click is near P2 (Handle 1)
  if ((x - x2_)*(x - x2_) + (y - y2_)*(y - y2_) < rw*rw) return 1;
  return -1;
}

void LineShape::MoveHandle(int handle_index, double x, double y) {
  if (handle_index == 0) { x1_ = x; y1_ = y; }
  else if (handle_index == 1) { x2_ = x; y2_ = y; }
}
string LineShape::ToSvg() const {
  stringstream ss;
  ss << "<line x1=\"" << x1_ << "\" y1=\"" << y1_ << "\" "
     << "x2=\"" << x2_ << "\" y2=\"" << y2_ << "\" "
     << "stroke=\"" << stroke_color_ << "\" "
     << "stroke-width=\"" << stroke_width_ << "\" />";
  return ss.str();
}