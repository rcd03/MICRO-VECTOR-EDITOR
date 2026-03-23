#ifndef MAINWINDOW_H_
#define MAINWINDOW_H_

#include <QMainWindow>
#include <QActionGroup>
#include "canvas.h"

class MainWindow : public QMainWindow {
  Q_OBJECT

 public:
  explicit MainWindow(QWidget* parent = nullptr);
  ~MainWindow() override;

 private slots:
  // Slot to handle toolbar button clicks
  void OnToolSelected(QAction* action);

 private:
  void CreateToolbar();
  void CreateMenuBar();
  QString current_file_path_; // Remembers where we saved the file
  Canvas* canvas_;
  QToolBar* toolbar_;
  QActionGroup* tool_action_group_;
  private slots:
  void OnFileNew();
  void OnFileOpen();
  void OnFileSave();
  void OnFileSaveAs();
  void OnFileClose();
};

#endif // MAINWINDOW_H_