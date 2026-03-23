#include "canvas.h"
#include "rectangle.h" // + other shape headers
#include "circle.h"
#include "straightline.h"
#include "hexagon.h"
#include "freehand.h"
#include "text.h"
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

void Canvas::SaveToSvg(const QString& filepath) {
  // We will write the file saving logic here in the next step!
  // 1. Try to open the file in Write & Text mode
  QFile file(filepath);
  if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
      QMessageBox::critical(this, "Error", "Could not open file for writing:\n" + filepath);
      return;
  }

  // 2. Create a text stream to write into the file
  QTextStream out(&file);

  // 3. Write the standard SVG Header
  // We use width/height 100% so it perfectly fits whatever screen opens it.
  out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"100%\" height=\"100%\">\n";

  // 4. Loop through every shape in exact order (Z-index from back to front)
  for (const auto& shape : shapes_) {
      // Get the C++ string from the shape, convert it to a Qt String, and write it
      out << "  " << QString::fromStdString(shape->ToSvg()) << "\n";
  }

  // 5. Write the SVG Footer
  out << "</svg>\n";

  // 6. Close the file securely
  file.close();
}
// HELPER 1: Extracts numbers (like x, y, width, radius)
double Canvas::ExtractDouble(const string& line, const string& attribute) {
    // We are looking for: attribute="
    string search_str = attribute + "=\"";
    size_t start_pos = line.find(search_str);
    if (start_pos == string::npos) return 0.0; // Not found!
    start_pos += search_str.length(); // Move index to the start of the actual number
    size_t end_pos = line.find("\"", start_pos); // Find the closing quote
    if (end_pos == string::npos) return 0.0;
    
    // Extract the number string and convert it to a double
    string value_str = line.substr(start_pos, end_pos - start_pos);
    try {
        return stod(value_str);
    } catch (...) {
        return 0.0; // Safe fallback if the text wasn't a valid number
    }
}

// HELPER 2: Extracts text strings (like colors or text content)
string Canvas::ExtractString(const string& line, const string& attribute) {
    string search_str = attribute + "=\"";
    size_t start_pos = line.find(search_str);
    
    if (start_pos == string::npos) return ""; 
    
    start_pos += search_str.length();
    size_t end_pos = line.find("\"", start_pos);
    
    if (end_pos == string::npos) return "";
    
    return line.substr(start_pos, end_pos - start_pos);
}