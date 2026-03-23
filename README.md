# Micro-Vector Editor (SVG)

#### Course: COP 290 - Programming Assignment 1



##### **Description**:

A lightweight, custom-built vector graphics editor inspired by Inkscape. This application allows users to create, modify, and serialize vector diagrams directly into the Scalable Vector Graphics (SVG) format. It is built entirely in C++ using the Qt framework for the graphical user interface.



##### 🌟 Core Features

* ###### Custom SVG Parser \& Serializer:

     Implements a genuine, zero-dependency C++ string-processing engine to read and write SVG files, strictly adhering to the assignment constraint of avoiding third-party XML libraries.



* ###### Polymorphic Graphics Engine:

     All shapes inherit from a base GraphicsObject, allowing seamless polymorphism for rendering, hit-detection, and SVG generation.



* ###### Inkscape-Style Rounded Rectangles:

     Supports independent X-radius (Rx) and Y-radius (Ry) controls for perfect elliptical corners.



* ###### Dynamic Styling:

     Real-time modification of stroke colors, fill colors, and stroke widths (with double-precision rendering).



* ###### Robust File Handling:

     Safe file management system with "Unsaved Changes" safeguards for New, Open, Save, and Close operations.

##### 

📐 Supported Shapes \& Interaction
The editor supports the creation and manipulation of the following primitives:
---



* ###### Rectangle \& Rounded Rectangle

###### 

* ###### Circle

###### 

* ###### Line (Features mathematically projected hit-detection for easy selection regardless of stroke width)

###### 

* ###### Hexagon

###### 

* ###### Freehand Sketch

###### 

* ###### Text (Includes dynamic font family and size rendering)





Manipulation \& Resizing:
Shapes are selected using a proximity-based hit-detection system that accounts for stroke width. Once selected, shapes display bounding-box handles. Dragging the shape body moves the object, while dragging the handles dynamically recalculates the geometry (e.g., resizing a circle's radius or stretching a rectangle's width/height).

Note->not a general rectangular bounding box is used for all , asif one created for a line , it would make it way much isefficient , as it would cover much large space than it deserves,

so the hit function is customised for each object accordingly by different distance formulae.



#### ⏪ Undo/Redo Architecture (The Command Pattern)



Instead of storing heavy memory snapshots of the canvas, this application utilizes the Command Pattern to manage the undo and redo stacks. Every user action (drawing, moving, styling, deleting) is encapsulated into a lightweight Command object (e.g., AddShapeCommand, MoveShapeCommand).

Undo: Pops the command from the Undo stack, calls its reverse operation, and pushes it to the Redo stack.

Redo: Pops from the Redo stack, re-executes the operation, and pushes it back to the Undo stack.



#### ⌨️ Keyboard Shortcuts



## Drawing Tools:



* ###### Ctrl+A : Selection Tool
* ###### Ctrl+R : Rectangle Tool
* ###### Ctrl+G : Circle Tool
* ###### Ctrl+L : Line Tool
* ###### Ctrl+H : Hexagon Tool
* ###### Ctrl+F : Freehand Tool
* ###### Ctrl+T : Text Tool



##### File Operations:



* ###### Ctrl+N : New Canvas
* ###### Ctrl+O : Open SVG File
* ###### Ctrl+S : Save
* ###### Ctrl+Shift+S : Save As...
* ###### Ctrl+W : Close File



##### Edit Operations:

* ###### Ctrl+Z : Undo
* ###### Ctrl+Y : Redo
* ###### Ctrl+X : Cut
* ###### Ctrl+C : Copy
* ###### Ctrl+V : Paste
* ###### Del : Delete Selected Shape



#### 🛠️ Build and Run Instructions



This project uses a standard CMake build system. The code is strictly divided into multiple files, each strictly under the 100-line limit.



1. ###### Create a build directory and navigate into it:

mkdir build
cd build



2. Generate the build files using CMake:
   cmake ..



1. Compile the executable:

---

make



4. Run the application:
   ./VectorEditor



##### FILE TREE


.
├── CMakeLists.txt
├── README.md
├── include
│   ├── Graphics\_Object.h
│   ├── canvas.h
│   ├── circle.h
│   ├── command.h
│   ├── freehand.h
│   ├── hexagon.h
│   ├── mainwindow.h
│   ├── rectangle.h
│   ├── straightline.h
│   └── text.h
└── src
├── Graphics\_Object.cpp
├── allsetters.cpp
├── canvas.cpp
├── circle.cpp
├── command.cpp
├── cutcopypastedel.cpp
├── freehand.cpp
├── hexagon.cpp
├── keypress.cpp
├── main.cpp
├── mainwindow.cpp
├── mainwindow\_menubar.cpp
├── mainwindow\_toolbar.cpp
├── mousemoveevent.cpp
├── mousepressevent.cpp
├── mousereleaseevent.cpp
├── readfromsvg.cpp
├── rectangle.cpp
├── savetosvg.cpp
├── straightline.cpp
└── text.cpp

## MADE BY->

###### RAGHAV CHANDAK

###### 2024CS10543

