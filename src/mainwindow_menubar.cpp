#include "mainwindow.h"
#include <QMenuBar>
#include <QFileDialog>
#include <QMessageBox>

#include "mainwindow.h"
#include <QMenuBar>
#include <QFileDialog>
#include <QMessageBox>


void MainWindow::CreateMenuBar() {
  // Qt automatically puts this at the very top of the window
  QMenu* file_menu = menuBar()->addMenu("File");

  QAction* new_action = file_menu->addAction("New");
  new_action->setShortcut(QKeySequence::New); // Ctrl+N
  connect(new_action, &QAction::triggered, this, &MainWindow::OnFileNew);

  QAction* open_action = file_menu->addAction("Open...");
  open_action->setShortcut(QKeySequence::Open); // Ctrl+O
  connect(open_action, &QAction::triggered, this, &MainWindow::OnFileOpen);

  QAction* save_action = file_menu->addAction("Save");
  save_action->setShortcut(QKeySequence::Save); // Ctrl+S
  connect(save_action, &QAction::triggered, this, &MainWindow::OnFileSave);

  QAction* save_as_action = file_menu->addAction("Save As...");
  save_as_action->setShortcut(QKeySequence::SaveAs); // Ctrl+Shift+S
  connect(save_as_action, &QAction::triggered, this, &MainWindow::OnFileSaveAs);

  file_menu->addSeparator();

  QAction* close_action = file_menu->addAction("Close");
  close_action->setShortcut(QKeySequence::Close); // Ctrl+W
  connect(close_action, &QAction::triggered, this, &MainWindow::OnFileClose);
}

void MainWindow::OnFileNew() {
  canvas_->Clear();
  current_file_path_.clear(); // Reset the file path
  setWindowTitle("Micro-Vector Editor - Untitled");
}

void MainWindow::OnFileOpen() {
  // Pops up the standard OS file explorer window!
  QString filename = QFileDialog::getOpenFileName(this, "Open SVG", "", "SVG Files (*.svg);;All Files (*)");
  if (!filename.isEmpty()) {
      canvas_->Clear(); // Wipe the current canvas
      current_file_path_ = filename;
      setWindowTitle("Micro-Vector Editor - " + current_file_path_);
      canvas_->LoadFromSvg(current_file_path_); // Pass to your parser
  }
}

void MainWindow::OnFileSaveAs() {
  QString filename = QFileDialog::getSaveFileName(this, "Save SVG As", "", "SVG Files (*.svg)");
  if (!filename.isEmpty()) {
      current_file_path_ = filename;
      setWindowTitle("Micro-Vector Editor - " + current_file_path_);
      canvas_->SaveToSvg(current_file_path_); // Pass to your serializer
  }
}

void MainWindow::OnFileSave() {
  if (current_file_path_.isEmpty()) {
      // If we haven't saved this file yet, redirect to "Save As"
      OnFileSaveAs();
  } else {
      // Otherwise, overwrite the existing file silently
      canvas_->SaveToSvg(current_file_path_);
  }
}

void MainWindow::OnFileClose() {
    // Only bother the user if there are actually shapes to save!
    if (canvas_->HasShapes()) {
        // ONE single question: Save, Don't Save, or Cancel?
        auto reply = QMessageBox::question(this, "Save Changes", 
            "Do you want to save changes to the current file before closing?", 
            QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        if (reply == QMessageBox::Yes) {
            // This safely handles both new files and existing files!
            OnFileSave(); 
        } else if (reply == QMessageBox::Cancel) {
            //nothing to be done here since we just want to return and not close the file
            return; 
        }
        // If they click 'No', we do nothing and let the code proceed to wipe the canvas.
    }

    // 3. Wipe the canvas but keep the application open
    canvas_->Clear();
    current_file_path_.clear();
    setWindowTitle("Micro-Vector Editor");
}