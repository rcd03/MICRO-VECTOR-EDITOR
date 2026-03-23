#ifndef COMMANDS_H_
#define COMMANDS_H_

#include <string>
#include <memory>
#include "Graphics_Object.h"

// Forward declaration (Tells compiler: "Canvas exists, trust me.")
class Canvas;
class RectShape; 

// Base Abstract Class
class Command {
 public:
  virtual ~Command() = default;
  virtual void Undo() = 0;
  virtual void Redo() = 0;
};

// Command for Adding a Shape
class AddShapeCommand : public Command {
 public:
  AddShapeCommand(Canvas* canvas, unique_ptr<GraphicsObject> shape);

  void Redo() override;
  void Undo() override;

 private:
  Canvas* canvas_;
  unique_ptr<GraphicsObject> shape_;
};

// Command for Moving a Shape
class MoveShapeCommand : public Command {
 public:
  MoveShapeCommand(GraphicsObject* shape, double dx, double dy);

  void Redo() override;
  void Undo() override;

 private:
  GraphicsObject* shape_;
  double dx_, dy_;
};

// Command for Changing Style
class StyleCommand : public Command {
 public:
  StyleCommand(GraphicsObject* shape, 
               string old_s, string new_s,
               string old_f, string new_f,
               double old_w, double new_w,
               double old_r, double new_r,
              double old_ry, double new_ry);

  void Redo() override;
  void Undo() override;

 private:
  void Apply(string s, string f, double w, double rx, double ry);
  
  GraphicsObject* shape_;
  string old_stroke_, new_stroke_;
  string old_fill_, new_fill_;
  double old_width_, new_width_;
  double old_radius_, new_radius_;
  double old_radius_y_, new_radius_y_;
};

class DeleteCommand : public Command {
 public:
  DeleteCommand(Canvas* canvas, unique_ptr<GraphicsObject> shape, int index);
  void Redo() override;

  void Undo() override;
 private:
  Canvas* canvas_;
  unique_ptr<GraphicsObject> shape_;
  int index_;
};
// Command for Resizing a Shape
class ResizeCommand : public Command {
 public:
  ResizeCommand(GraphicsObject* shape, int handle_index, 
                double start_x, double start_y, 
                double end_x, double end_y);

  void Redo() override ;
  void Undo() override;
 private:
  GraphicsObject* shape_;
  int handle_index_;
  double start_x_, start_y_;
  double end_x_, end_y_;
};
#endif // COMMANDS_H_