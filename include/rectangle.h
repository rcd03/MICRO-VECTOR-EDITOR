#ifndef RECTANGLE_H_
#define RECTANGLE_H_

#include "Graphics_Object.h"

class RectShape : public GraphicsObject {
 public:
  RectShape(double x, double y, double width, double height);
  unique_ptr<GraphicsObject> Clone() const override;
  void Draw(QPainter* painter) const override;
  string ToSvg() const override;
  bool Contains(double x, double y) const override;
  // Setters for geometry
  void SetCornerRadii(double rx, double ry);
  double GetCornerRadius();
  double GetCornerRadiusY();
  void Move(double dx, double dy) override;
  void DrawHandles(QPainter* painter) const override;
  int GetHandleAt(double x, double y) const override;
  void MoveHandle(int handle_index, double x, double y) override;
 private:
  double x_;
  double y_;
  double width_;
  double height_;
  double rx_;
  double ry_;
};

#endif  // RECTANGLE_H_