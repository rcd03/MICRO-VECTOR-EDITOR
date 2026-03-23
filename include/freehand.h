#ifndef FREEHAND_SHAPE_H_
#define FREEHAND_SHAPE_H_

#include "Graphics_Object.h"
#include <utility>

class FreehandShape : public GraphicsObject {
 public:
  FreehandShape();
  unique_ptr<GraphicsObject> Clone() const override;
  void AddPoint(double x, double y);
  void Draw(QPainter* painter) const override;
  bool Contains(double x, double y) const override;
  string ToSvg() const override;
  void Move(double dx, double dy) override;
  void DrawHandles(QPainter* painter) const override;
  int GetHandleAt(double x, double y) const override;
  void MoveHandle(int handle_index, double x, double y) override;
 private:
  vector<pair<double, double>> points_;
};

#endif  // FREEHAND_SHAPE_H_