#ifndef GRAPHICS_OBJECT_H_
#define GRAPHICS_OBJECT_H_
using namespace std;
#include <string>
#include <vector>
#include <memory>
using namespace std;
// Forward declaration for Qt
class QPainter;

// Abstract base class for all vector shapes
class GraphicsObject {
 public:
  GraphicsObject();
  virtual ~GraphicsObject();
  // Creates a deep copy of the object for the Undo Stack
  virtual unique_ptr<GraphicsObject> Clone() const = 0;
  // Pure virtual methods that all shapes must implement
  virtual void Draw(QPainter* painter) const = 0;
  virtual void DrawHandles(QPainter* painter) const = 0; // NEW: Draw the little squares
  void DrawHandle(QPainter* painter, double x, double y) const ; // Helper to draw a single handle

  virtual string ToSvg() const = 0;
  // Returns true if the point (x, y) is inside or on the shape
  virtual bool Contains(double x, double y) const = 0;
  virtual void Move(double dx, double dy) = 0;         // Move the whole shape
  virtual int GetHandleAt(double x, double y) const = 0; // Returns -1 if no handle, otherwise returns the index of the handle
  virtual void MoveHandle(int handle_index, double x, double y) = 0; // Move a specific handle
  // Setters and Getters for common attributes
  void SetStrokeColor(const string& color);
  string GetStrokeColor() const;

  void SetFillColor(const string& color);
  string GetFillColor() const;
  void SetStrokeWidth(double width);
  double GetStrokeWidth() const;

 protected:
  string stroke_color_;
  string fill_color_;
  double stroke_width_;
};

#endif  // GRAPHICS_OBJECT_H_