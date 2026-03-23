#ifndef HEXAGON_SHAPE_H_
#define HEXAGON_SHAPE_H_

#include "Graphics_Object.h"

class HexagonShape : public GraphicsObject {
 public:
  // Now defined by Center (cx, cy) and one Vertex (vx, vy)
  HexagonShape(double cx, double cy, double vx, double vy);
  unique_ptr<GraphicsObject> Clone() const override;
  void Draw(QPainter* painter) const override;
  string ToSvg() const override;
  bool Contains(double x, double y) const override;
  void Move(double dx, double dy) override;
  void DrawHandles(QPainter* painter) const override;
  int GetHandleAt(double x, double y) const override;
  void MoveHandle(int handle_index, double x, double y) override;
 private:
  double cx_, cy_; // Center
  double vx_, vy_; // The handle vertex
};

#endif  // HEXAGON_SHAPE_H_