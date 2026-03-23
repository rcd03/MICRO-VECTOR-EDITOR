#include "circle.h"
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QPointF>
#include <QColor> 
#include <sstream>
#include <cmath> // Ensure this is included

CircleShape::CircleShape(double cx, double cy, double r)
    : cx_(cx), cy_(cy), r_(r) {
        vx_ = cx_ + r_; // Initial handle position to the right of the center
        vy_ = cy_;
    }
unique_ptr<GraphicsObject> CircleShape::Clone() const {
  return make_unique<CircleShape>(*this);
}
void CircleShape::Draw(QPainter* painter) const {
    QPen pen(QColor(QString::fromStdString(stroke_color_)));
    pen.setWidth(stroke_width_);
    painter->setPen(pen);

    if (fill_color_ == "none") {
        painter->setBrush(Qt::NoBrush);
    } else {
        painter->setBrush(QColor(QString::fromStdString(fill_color_)));
    }
    // Calculate dynamic radius
    double dx = vx_ - cx_;
    double dy = vy_ - cy_;
    double r = sqrt(dx*dx + dy*dy);
    // Qt draws ellipses from a bounding rectangle, or center+radii
    painter->drawEllipse(QPointF(cx_, cy_), r, r);
}

bool CircleShape::Contains(double x, double y) const {
  double dx = x - cx_;
  double dy = y - cy_;
  // Check squared distance to avoid expensive sqrt()
  return (dx * dx + dy * dy) <= (r_ * r_);
}

void CircleShape::DrawHandles(QPainter* painter) const {
    DrawHandle(painter, cx_, cy_); // Center Handle
    DrawHandle(painter, vx_, vy_); // Rim Handle
}
void CircleShape::Move(double dx, double dy) {
    // Crucial: Move BOTH points so the size doesn't change!
    cx_ += dx; cy_ += dy;
    vx_ += dx; vy_ += dy;
}

int CircleShape::GetHandleAt(double x, double y) const {
    const double kHandleSize = 16.0; // Tolerance squared (8x8 box)
    
    // Check Rim Handle (Index 1) first (often easier to grab)
    if ((x - vx_)*(x - vx_) + (y - vy_)*(y - vy_) < kHandleSize) return 1;
    
    // Check Center Handle (Index 0)
    if ((x - cx_)*(x - cx_) + (y - cy_)*(y - cy_) < kHandleSize) return 0;
    
    return -1;
}
void CircleShape::MoveHandle(int handle_index, double x, double y) {
    if (handle_index == 0) {
        // Move Center: We must move the rim point too to keep radius constant
        double dx = x - cx_;
        double dy = y - cy_;
        cx_ += dx; cy_ += dy;
        vx_ += dx; vy_ += dy; 
    } else if (handle_index == 1) {
        // Move Rim: Just update vertex (this changes the radius/size)
        vx_ = x;
        vy_ = y;
    }
}

string CircleShape::ToSvg() const {
  stringstream ss;
  ss << "<circle cx=\"" << cx_ << "\" cy=\"" << cy_ << "\" "
     << "r=\"" << r_ << "\" "
     << "stroke=\"" << stroke_color_ << "\" "
     << "stroke-width=\"" << stroke_width_ << "\" "
     << "fill=\"" << fill_color_ << "\" />";
  return ss.str();
}