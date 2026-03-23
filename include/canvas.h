#ifndef CANVAS_H_
#define CANVAS_H_
#include <QString> // Add this at the top
#include <QWidget>//QWidget is the "blank canvas" of the Qt world. 
// It is the base class for almost everything you see on the screen in a Qt application.
#include <vector>
#include <memory>
#include "Graphics_Object.h"
class Command;
// Enum to track which tool is currently active
enum class ToolType {
  kSelection,
  kRect,
  kCircle,
  kLine,
  kHexagon,
  kFreehand,
  kText
};

class Canvas : public QWidget {
  Q_OBJECT
 public:
 // Setters for the current drawing style
  explicit Canvas(QWidget* parent = nullptr);
  ~Canvas() override;
  // Sets the current tool (called from MainWindow)
  void SetTool(ToolType tool);
  void SetCurrentStrokeWidth(double width);
  void SetCurrentCornerRadius(double radius);
  void SetCurrentCornerRadiusY(double radius);
  void SetCurrentStrokeColor(const string& color);
  void SetCurrentFillColor(const string& color);
  // Adds a shape explicitly (useful for loading files later)
  void AddShape(unique_ptr<GraphicsObject> shape);
  bool HasShapes() const;
  // Helper for AddShapeCommand
  unique_ptr<GraphicsObject> PopLastShape(); 
  void DeleteSelection();
  void Copy();
  void Paste();
  void Cut();
  // Helper for DeleteCommand
  unique_ptr<GraphicsObject> RemoveShapeAtIndex(int index);
  // Helper to put a shape back in its exact original spot
  void InsertShapeAtIndex(int index, unique_ptr<GraphicsObject> shape);
  // Command System
  void PushCommand(unique_ptr<Command> cmd);
  void Undo();
  void Redo();
  void SetCurrentFontSize(int size);
  void SetCurrentFontFamily(const string& family);
  void Clear();
  void SaveToSvg(const QString& filepath);
  void LoadFromSvg(const QString& filepath);
  string ExtractString(const string& line, const string& attribute);
  double ExtractDouble(const string& line, const string& attribute);
 protected:
  // The master painting function
  void paintEvent(QPaintEvent* event) override;
  void keyPressEvent(QKeyEvent *event) override;
  // Mouse interaction overrides
  void mousePressEvent(QMouseEvent* event) override;
  void mouseMoveEvent(QMouseEvent* event) override;
  void mouseReleaseEvent(QMouseEvent* event) override;
 private:
  // All committed shapes
  string current_stroke_color_;
  double current_stroke_width_;
  double current_corner_radius_;
  double current_corner_radius_y_;
  string current_fill_color_;
  vector<unique_ptr<GraphicsObject>> shapes_;
  int selected_shape_index_; // -1 means nothing selected
  // The tool currently selected in the toolbar
  ToolType current_tool_;
  int current_font_size_;
  string current_font_family_;
  // The shape currently being drawn (ghost shape)
  unique_ptr<GraphicsObject> temp_shape_; 
  // State variables for interaction
  bool is_drawing_;
  QPoint start_point_;
  enum InteractionMode { kIdle, kDrawing, kMoving, kResizing,kTyping };
  InteractionMode interaction_mode_;
  int drag_handle_index_; // Which handle are we dragging?
  QPoint last_mouse_pos_; // To calculate dx, dy for moving
  // Stacks now store Commands, not full vectors!
  vector<unique_ptr<Command>> undo_stack_;
  vector<unique_ptr<Command>> redo_stack_;
  unique_ptr<GraphicsObject> clipboard_; // Stores the copied object
};
#endif // CANVAS_H_