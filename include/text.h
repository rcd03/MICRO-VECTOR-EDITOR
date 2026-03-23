#ifndef TEXT_SHAPE_H_
#define TEXT_SHAPE_H_

#include "Graphics_Object.h"
#include <string>

class TextShape : public GraphicsObject {
 public:
  TextShape(double x, double y, const string& text = "");

  void Draw(QPainter* painter) const override;
  void DrawHandles(QPainter* painter) const override;
  string ToSvg() const override;
  
  bool Contains(double x, double y) const override;
  void Move(double dx, double dy) override;
  int GetHandleAt(double x, double y) const override;
  void MoveHandle(int handle_index, double x, double y) override;
  
  unique_ptr<GraphicsObject> Clone() const override;

  // Text-specific functionality
  void AppendText(const string& text);
  void RemoveLastChar();
  void SetTextContent(const string& text) ;
  void SetFontFamily(const string& family);
  void SetFontSize(int size);
  string GetText() const;

 private:
  double x_, y_;
  string text_;
  string font_family_;
  int font_size_;
  
  // Cached dimensions for accurate mouse selection (Contains logic)
  mutable double text_width_;
  mutable double text_height_;
};

#endif  // TEXT_SHAPE_H_