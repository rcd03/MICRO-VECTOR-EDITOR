#include "canvas.h"
#include "command.h"
#include "Graphics_Object.h"
unique_ptr<GraphicsObject> Canvas::RemoveShapeAtIndex(int index) {
  if (index < 0 || index >= shapes_.size()) return nullptr;
  
  // Move the shape out of the vector
  unique_ptr<GraphicsObject> shape = std::move(shapes_[index]);
  
  // Erase the empty spot
  shapes_.erase(shapes_.begin() + index);
  
  selected_shape_index_ = -1; // Deselect
  update();
  return shape;
}
void Canvas::InsertShapeAtIndex(int index, unique_ptr<GraphicsObject> shape) {
  // 1. Safety check to prevent crashing if the index is somehow out of bounds
  if (index < 0) index = 0;
  if (index > shapes_.size()) index = shapes_.size();

  // 2. Insert the shape at the exact memory location
  shapes_.insert(shapes_.begin() + index, std::move(shape));
  
  // 3. Optional: Select the restored shape so the user sees it came back
  selected_shape_index_ = index;
  update();
}

// 1. Copy (No Undo needed, purely memory)
void Canvas::Copy() {
  if (selected_shape_index_ != -1) {
    clipboard_ = shapes_[selected_shape_index_]->Clone();
  }
}

// 2. Paste (reuses AddShapeCommand)
void Canvas::Paste() {
  if (!clipboard_) return;

  // Clone the clipboard (so we can paste the same object 50 times)
  auto new_shape = clipboard_->Clone();
  
  // Offset it slightly so it doesn't appear EXACTLY on top of the original
  new_shape->Move(20, 20);

  // We reuse the existing command! 
  // This automatically adds it to the Undo Stack.
  auto cmd = make_unique<AddShapeCommand>(this, std::move(new_shape));
  PushCommand(std::move(cmd)); 
}

// 3. Cut (reuses DeleteCommand)
void Canvas::Cut() {
  Copy();            // Step 1: Save to memory
  DeleteSelection(); // Step 2: Remove from canvas (This pushes a DeleteCommand)
}

// 4. Delete Selection (The Helper)
void Canvas::DeleteSelection() {
  if (selected_shape_index_ == -1) return;

  // We need to implement this DeleteCommand logic 
  // (This matches the class I gave you in the previous prompt)
  int idx = selected_shape_index_;
  unique_ptr<GraphicsObject> removed_shape = RemoveShapeAtIndex(idx);

  if (removed_shape) {
      auto cmd = make_unique<DeleteCommand>(this, std::move(removed_shape), idx);
      // Directly push to undo stack (don't execute Redo, we just did it)
      undo_stack_.push_back(std::move(cmd));
      redo_stack_.clear();
  }
}