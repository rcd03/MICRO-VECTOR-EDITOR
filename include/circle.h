#ifndef CIRCLE_SHAPE_H_
#define CIRCLE_SHAPE_H_

#include "Graphics_Object.h"

class CircleShape : public GraphicsObject {
 public:
  CircleShape(double cx, double cy, double r);
  bool Contains(double x, double y) const override;
  unique_ptr<GraphicsObject> Clone() const override;
  void Draw(QPainter* painter) const override;
  string ToSvg() const override;
  void Move(double dx, double dy) override;
  void DrawHandles(QPainter* painter) const override;
  int GetHandleAt(double x, double y) const override;
  void MoveHandle(int handle_index, double x, double y) override;
 private:
  double cx_;
  double cy_;
  double r_;double vx_;double vy_; // For handle movement
};

#endif  // CIRCLE_SHAPE_H_