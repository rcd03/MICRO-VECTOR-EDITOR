#include "Graphics_Object.h"
#include <QPainter>
GraphicsObject::GraphicsObject() 
    : stroke_color_("black"), fill_color_("none"), stroke_width_(1) {}

GraphicsObject::~GraphicsObject() {}

void GraphicsObject::DrawHandle(QPainter* painter, double x, double y) const {
  painter->setPen(Qt::black);
  painter->setBrush(Qt::white);
  // Draw a 8x8 square centered at x,y
  painter->drawRect(QRectF(x - 4, y - 4, 8, 8));
}
void GraphicsObject::SetStrokeColor(const string& color) {
  stroke_color_ = color;
}

string GraphicsObject::GetStrokeColor() const {
  return stroke_color_;
}

void GraphicsObject::SetFillColor(const string& color) {
  fill_color_ = color;
}

string GraphicsObject::GetFillColor() const {
  return fill_color_;
}

void GraphicsObject::SetStrokeWidth(double width) {
  stroke_width_ = width;
}

double GraphicsObject::GetStrokeWidth() const {
  return stroke_width_;
}