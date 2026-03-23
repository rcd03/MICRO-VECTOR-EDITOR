#include "canvas.h"
#include "text.h"
#include "command.h"
#include <QKeyEvent>  
void Canvas::keyPressEvent(QKeyEvent* event) {
  if (interaction_mode_ != InteractionMode::kTyping || !temp_shape_) {
      QWidget::keyPressEvent(event); // Qt handle normal shortcuts like our short cut keys other
      return;
  }
  auto* text_shape = dynamic_cast<TextShape*>(temp_shape_.get());
  if (!text_shape) return;
  if (event->key() == Qt::Key_Backspace) {
      text_shape->RemoveLastChar();
  } 
  else if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter || event->key() == Qt::Key_Escape) {
      // Finish typing
      if (!text_shape->GetText().empty()) {
          auto cmd = make_unique<AddShapeCommand>(this, std::move(temp_shape_));
          PushCommand(std::move(cmd));
      }
      temp_shape_ = nullptr;
      interaction_mode_ = InteractionMode::kIdle;
  }  
  else {
      // Add the typed character
      text_shape->AppendText(event->text().toStdString());
  }
  update(); // Redraw canvas so you see the letters appear
}
