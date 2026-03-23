#ifndef STRAIGHTLINE_H_
#define STRAIGHTLINE_H_

#include "Graphics_Object.h"

class LineShape : public GraphicsObject {
 public:
  LineShape(double x1, double y1, double x2, double y2);
  unique_ptr<GraphicsObject> Clone() const override;
  bool Contains(double x, double y) const override;
  void Draw(QPainter* painter) const override;
  string ToSvg() const override;
  void Move(double dx, double dy) override;
  void DrawHandles(QPainter* painter) const override;
  int GetHandleAt(double x, double y) const override;
  void MoveHandle(int handle_index, double x, double y) override;
 private:
  double x1_;
  double y1_;
  double x2_;
  double y2_;
};

#endif  // STRAIGHTLINE_H_