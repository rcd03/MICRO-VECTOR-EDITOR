#include "freehand.h"
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QColor>
#include <QRectF>
#include <QPolygonF>
#include <sstream>
#include <cmath>
#include <algorithm>
FreehandShape::FreehandShape() {
  fill_color_ = "none"; }// Freehand usually has no fill
unique_ptr<GraphicsObject> FreehandShape::Clone() const {
  return make_unique<FreehandShape>(*this);}
void FreehandShape::AddPoint(double x, double y) {
  points_.push_back({x, y});}
void FreehandShape::Draw(QPainter* painter) const {
    if (points_.size() < 2) return;
    QPen pen(QColor(QString::fromStdString(stroke_color_)));
    pen.setWidth(stroke_width_);
    painter->setPen(pen);
    painter->setBrush(Qt::NoBrush);// Freehand usually has no fill, just a stroke
    QPolygonF polyline;
    for (const auto& p : points_) {
        polyline << QPointF(p.first, p.second);
    }
    painter->drawPolyline(polyline);
}
double DistSq(double x1, double y1, double x2, double y2) {
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
}
bool FreehandShape::Contains(double x, double y) const {
    double kTolerance = max(3.0, this->GetStrokeWidth() / 2.0); // Stricter tolerance for freehand (Todo #13)
    if (points_.size() < 2) return false;
    // Check every segment in the polyline
    for (size_t i = 0; i < points_.size() - 1; ++i) {
        double x1 = points_[i].first;
        double y1 = points_[i].second;
        double x2 = points_[i+1].first;
        double y2 = points_[i+1].second;
        double l2 = DistSq(x1, y1, x2, y2);
        if (l2 == 0) continue;
        double t = ((x - x1) * (x2 - x1) + (y - y1) * (y2 - y1)) / l2;
        t = max(0.0, min(1.0, t));
        double proj_x = x1 + t * (x2 - x1);
        double proj_y = y1 + t * (y2 - y1);
        if (sqrt(DistSq(x, y, proj_x, proj_y)) <= kTolerance) {
            return true; // Hit found!
        }}
    return false;}
void FreehandShape::Move(double dx, double dy) {
    for (auto& p : points_) {
        p.first += dx;
        p.second += dy; }}
void FreehandShape::DrawHandles(QPainter* painter) const {
  if (points_.empty()) return;
    DrawHandle(painter, points_.front().first, points_.front().second);// Draw handle at Start (Index 0)
    DrawHandle(painter, points_.back().first, points_.back().second);// Draw handle at End (Index 1)
}
int FreehandShape::GetHandleAt(double x, double y) const {
    const double kHandleSize = max(4.0, this->GetStrokeWidth() / 2.0); // Handle hitbox size
    if (points_.empty()) return -1;
    if (DistSq(x, y, points_.front().first, points_.front().second) < kHandleSize * kHandleSize) {// Check Start Handle (Index 0)
        return 0;    }
    if (DistSq(x, y, points_.back().first, points_.back().second) < kHandleSize * kHandleSize) {// Check End Handle (Index 1)
        return 1;    }
    return -1; }
void FreehandShape::MoveHandle(int handle_index, double x, double y) {
    if (points_.size() < 2) return;
    if (handle_index == 0) {
        double old_x = points_.front().first; // Moving Start Point (Rubber Band Effect)
        double old_y = points_.front().second;
        double dx = x - old_x;
        double dy = y - old_y;
        int n = points_.size();
        for (int i = 0; i < n; ++i) {
            double factor = 1.0 - (double)i / (n - 1);// Factor decreases from 1.0 (at start) to 0.0 (at end) 
            points_[i].first += dx * factor;
            points_[i].second += dy * factor;
        }} 
    else if (handle_index == 1) {
        double old_x = points_.back().first;// Moving End Point
        double old_y = points_.back().second;
        double dx = x - old_x;
        double dy = y - old_y;
        int n = points_.size();
        for (int i = 0; i < n; ++i) {
            double factor = (double)i / (n - 1);// Factor increases from 0.0 (at start) to 1.0 (at end)
            points_[i].first += dx * factor;
            points_[i].second += dy * factor;
        }}}
string FreehandShape::ToSvg() const {
  stringstream ss;
  ss << "<polyline points=\"";
  for (const auto& p : points_) {
    ss << p.first << "," << p.second << " ";  }
  ss << "\" stroke=\"" << stroke_color_ << "\" "
     << "stroke-width=\"" << stroke_width_ << "\" "
     << "fill=\"none\" />";
  return ss.str();}