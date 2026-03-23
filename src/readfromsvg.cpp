#include "canvas.h"
#include "rectangle.h" // + other shape headers
#include "circle.h"
#include "straightline.h"
#include "hexagon.h"
#include "freehand.h"
#include "text.h"
#include <memory>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>
using namespace std;
void set_features_for_shape(GraphicsObject* shape,string stroke_color,string fill_color,double stroke_width) {
    shape->SetStrokeColor(stroke_color);
    shape->SetFillColor(fill_color);
    shape->SetStrokeWidth(stroke_width);
  }
void Canvas::LoadFromSvg(const QString& filepath) {
  QFile file(filepath);  // Open the file for reading
  if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
      QMessageBox::critical(this, "Error", "Could not open file for reading:\n" + filepath);
      return;
  }
  this->Clear(); // Clear existing shapes before loading new oness
  QTextStream in(&file);  // Create a text stream to read from the file
  while (!in.atEnd()) {  // Read each line and parse shapes
      QString line = in.readLine().trimmed();
      if (line.isEmpty() || line.contains("<svg") || line.contains("</svg>")) {
          continue;}//last or first lines or empty lines, ignore them
      string line_str = line.toStdString();// Extract the shape type (first word before space)
      size_t space_pos = line_str.find(' ');
      string shape_type = (space_pos != string::npos) 
          ? line_str.substr(1, space_pos - 1) : line_str.substr(1); // Remove '<' and get tag name
      if (shape_type == "rect") {
          double x = ExtractDouble(line_str, "x");
          double y = ExtractDouble(line_str, "y");
          double width = ExtractDouble(line_str, "width");
          double height = ExtractDouble(line_str, "height");
          double rx_ = ExtractDouble(line_str, "rx");
          double ry_ = ExtractDouble(line_str, "ry");
          string stroke_color = ExtractString(line_str, "stroke");
          string fill_color = ExtractString(line_str, "fill");
          int stroke_width = static_cast<int>(ExtractDouble(line_str, "stroke-width"));
          auto new_rect = make_unique<RectShape>(x, y, width, height);
          set_features_for_shape(new_rect.get(), stroke_color, fill_color, stroke_width);
            new_rect->SetCornerRadii(rx_, ry_); // Set both corner radii for rectangles
          shapes_.push_back(std::move(new_rect));
      }
      else if (shape_type == "circle") {
          double cx = ExtractDouble(line_str, "cx");
          double cy = ExtractDouble(line_str, "cy");
          double r = ExtractDouble(line_str, "r");
          string stroke_color = ExtractString(line_str, "stroke");
          string fill_color = ExtractString(line_str, "fill");
          int stroke_width = static_cast<int>(ExtractDouble(line_str, "stroke-width"));
          auto new_circle = make_unique<CircleShape>(cx, cy, r);
          set_features_for_shape(new_circle.get(), stroke_color, fill_color, stroke_width); // Circles don't have corner radius
          shapes_.push_back(std::move(new_circle));
      }
      else if (shape_type == "line") {
          double x1 = ExtractDouble(line_str, "x1");
          double y1 = ExtractDouble(line_str, "y1");
          double x2 = ExtractDouble(line_str, "x2");
          double y2 = ExtractDouble(line_str, "y2");
          string stroke_color = ExtractString(line_str, "stroke");
          int stroke_width = static_cast<int>(ExtractDouble(line_str, "stroke-width"));
          auto new_line = make_unique<LineShape>(x1, y1, x2, y2);
            set_features_for_shape(new_line.get(), stroke_color, "none", stroke_width); // Lines don't have fill or corner radius
          shapes_.push_back(std::move(new_line));
      }
    else if (shape_type == "polygon" && line_str.find("class=\"hexagon\"") != std::string::npos) {          
          double cx = ExtractDouble(line_str, "cx");
          double cy = ExtractDouble(line_str, "cy");
          double vx = ExtractDouble(line_str, "vx");
          double vy = ExtractDouble(line_str, "vy");
          string stroke_color = ExtractString(line_str, "stroke");
          string fill_color = ExtractString(line_str, "fill");
          int stroke_width = static_cast<int>(ExtractDouble(line_str, "stroke-width"));
          auto new_hexagon = make_unique<HexagonShape>(cx, cy, vx, vy);
          set_features_for_shape(new_hexagon.get(), stroke_color, fill_color, stroke_width); // Hexagons don't have corner radius
          shapes_.push_back(std::move(new_hexagon));
      }
      else if (shape_type == "text") {
          double x = ExtractDouble(line_str, "x");
          double y = ExtractDouble(line_str, "y");
          string font_family = ExtractString(line_str, "font-family");
          int font_size = static_cast<int>(ExtractDouble(line_str, "font-size"));
          string stroke_color = ExtractString(line_str, "stroke");
          string text_content = ExtractString(line_str, "written"); // Assuming you used "written" attribute for text content
          auto new_text = make_unique<TextShape>(x, y);
          set_features_for_shape(new_text.get(), stroke_color, "none", 1); // Text doesn't have fill or corner radius, default stroke width to 1
          new_text->SetFontFamily(font_family);
          new_text->SetTextContent(text_content);
          shapes_.push_back(std::move(new_text));
      }
      else{
        string parse=ExtractString(line_str,"points");
        if(!parse.empty()){
            // This is a very naive way to detect a freehand shape, you might want to add a specific attribute in your SVG export to identify freehand shapes more reliably.
            auto new_freehand = make_unique<FreehandShape>();
            new_freehand->SetStrokeColor(ExtractString(line_str, "stroke"));
            new_freehand->SetStrokeWidth(static_cast<int>(ExtractDouble(line_str, "stroke-width")));
            int i=0;
            int n=parse.size();
            while(i<n){
              int j=0;string x_str="",y_str="";
              while(i<n && parse[i]!=',') x_str+=parse[i++];
              i++; // skip comma
              while(i<n && parse[i]!=' ') y_str+=parse[i++];
              i++; // skip space
              try{
                double x=stod(x_str);
                double y=stod(y_str);
                new_freehand->AddPoint(x, y);
              }
              catch(const invalid_argument& e){// Handle invalid point data gracefully
              }
            }
            shapes_.push_back(std::move(new_freehand));
      }
  }
  file.close(); // Close the file
  update(); // Refresh the canvas
}
}