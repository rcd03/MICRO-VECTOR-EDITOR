#include "text.h"
#include <QPainter>
#include <QFont>
#include <QFontMetrics>
#include <sstream>

TextShape::TextShape(double x, double y, const string& text)
    : x_(x), y_(y), text_(text), font_family_("Arial"), font_size_(16),
      text_width_(0), text_height_(0) {
    stroke_color_ = "#000000"; // Default black
}

void TextShape::AppendText(const string& text) { text_ += text; }
void TextShape::RemoveLastChar() { if (!text_.empty()) text_.pop_back(); }
void TextShape::SetFontFamily(const string& family) { font_family_ = family; }
void TextShape::SetFontSize(int size) { font_size_ = size; }
string TextShape::GetText() const { return text_; }
void TextShape::Draw(QPainter* painter) const {
  QFont font(QString::fromStdString(font_family_), font_size_);
  painter->setFont(font);
  
  // Note: SVG Text uses 'fill' for the text color, but we map it to our stroke_color_ 
  // so your existing toolbar color picker works automatically!
  painter->setPen(QColor(QString::fromStdString(stroke_color_)));
  
  // Measure text to create a bounding box for the "Contains" function
  QFontMetrics metrics(font);
  text_width_ = metrics.horizontalAdvance(QString::fromStdString(text_));
  text_height_ = metrics.height();

  // Draw. We offset Y by ascent so (x_, y_) represents the top-left corner.
  painter->drawText(x_, y_ + metrics.ascent(), QString::fromStdString(text_));
}

// void TextShape::DrawHandles(QPainter* painter) const {
//   DrawHandle(painter, x_, y_); // Just one handle at top-left for moving
// }
void TextShape::DrawHandles(QPainter* painter) const {
  // 1. Draw a dashed box around the text to clearly show it is selected
  QPen dashed_pen(Qt::darkGray);
  dashed_pen.setStyle(Qt::DashLine);
  dashed_pen.setWidth(1);
  painter->setPen(dashed_pen);
  painter->setBrush(Qt::NoBrush); // Transparent inside
  
  // We use the text_width_ and text_height_ we measured earlier!
  painter->drawRect(x_, y_, text_width_, text_height_);

  // 2. Draw the standard handle at the top-left corner so the user knows they can drag it
  // (Assuming DrawHandle is a helper in your base GraphicsObject class)
  DrawHandle(painter, x_, y_); 
}
bool TextShape::Contains(double x, double y) const {
  // Simple Bounding Box check using our measured width/height
  return (x >= x_ && x <= x_ + text_width_ &&
          y >= y_ && y <= y_ + text_height_);
}

void TextShape::Move(double dx, double dy) { x_ += dx; y_ += dy; }

int TextShape::GetHandleAt(double x, double y) const {
  if (abs(x - x_) < 8.0 && abs(y - y_) < 8.0) return 0;
  return -1;
}

void TextShape::MoveHandle(int handle_index, double x, double y) {
  if (handle_index == 0) { x_ = x; y_ = y; }
}
unique_ptr<GraphicsObject> TextShape::Clone() const {
  return make_unique<TextShape>(*this);
}
  void TextShape::SetTextContent(const string& text) { text_ = text; }
std::string TextShape::ToSvg() const {
    std::stringstream ss;
    ss << "<text x=\"" << x_ << "\" y=\"" << y_ 
       << "\" font-family=\"" << font_family_ 
       << "\" font-size=\"" << font_size_ 
       << "\" fill=\"" << stroke_color_ 
       << "\" written=\"" << text_ << "\">" 
       << text_ << "</text>";
    return ss.str();
}