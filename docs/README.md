# KVNE Documentation

**KiiZExd Visual Novel Engine (KVNE)**  
A code-first Visual Novel Engine project written in C++ and SDL2.

> **Development Status:** KVNE is currently under development. This documentation covers the API currently implemented in the repository.

## Contents

1. Overview
2. Requirements
3. Project Structure
4. Basic Setup
5. Initialization Order
6. Window Configuration
7. System Configuration
8. Background Color
9. Drawing API
10. Application Loop
11. About and License
12. Current Limitations

## 1. Overview

KVNE is a code-first Visual Novel Engine project inspired by Ren'Py, written in C++ using SDL2.

Main header:

```cpp
#include "KVNE_renderer.h"
```

All current APIs are available inside the `KVNE` namespace.

## 2. Requirements

- C++17 compatible compiler
- SDL2 development library
- Windows OS (current helper uses Windows API)
- MSYS2 UCRT64 recommended for the current development setup

Example compilation command:

```bash
g++ main.cpp -o KVNE.exe -std=c++17 -lmingw32 -lSDL2
```

Adjust this command according to your SDL2 installation.

## 3. Project Structure

```text
KVNE/
├── KVNE_renderer.h
├── main.cpp
├── src/
│   ├── helper.hpp
│   └── window.hpp
├── lib/
│   ├── drawing.hpp
│   └── initializer.hpp
└── docs/
    └── README.md
```

## 4. Basic Setup

```cpp
#include "KVNE_renderer.h"

int main(){

    KVNE::Window::name = "My Project";
    KVNE::Window::width = 800;
    KVNE::Window::height = 600;

    KVNE::System::Vsync = true;
    KVNE::System::GPU = true;

    if(!KVNE::Start::Init()){
        return -1;
    }

    while(KVNE::Running()){
        KVNE::Update();

        KVNE::Draw::Rectangle(100, 100, 200, 100);

        KVNE::Render();
    }

    KVNE::cleanup();
}
```

## 5. Initialization Order

**IMPORTANT:** Configure `KVNE::Window::*` and `KVNE::System::*` before calling `KVNE::Init()`.

These settings are read during initialization.

Changing them after initialization will not automatically reconfigure the existing SDL window or renderer.

Recommended order:

1. Configure window settings.
2. Configure system settings.
3. Call `KVNE::Start::Init()`.
4. Start the application loop.
5. Call `KVNE::cleanup()` after the loop.

## 6. Window Configuration

Available settings:

| Variable | Type | Default |
|---|---|---|
| `Window::name` | `std::string` | `"KiiZExd VN Engine"` |
| `Window::width` | `int` | `800` |
| `Window::height` | `int` | `600` |

Example:

```cpp
KVNE::Window::name = "My Game";
KVNE::Window::width = 1280;
KVNE::Window::height = 720;
```

Configure these before `KVNE::Start::Init()`.

## 7. System Configuration

Available settings:

| Variable | Type | Default | Description |
|---|---|---|---|
| `System::Vsync` | `bool` | `true` | Requests synchronized presentation |
| `System::GPU` | `bool` | `false` | Selects accelerated or software renderer |

Example:

```cpp
KVNE::System::Vsync = true;
KVNE::System::GPU = true;
```

These values are used during renderer creation. Hardware acceleration availability depends on the system and SDL2 backend.

## 8. Background Color

`KVNE::Color` controls the background color used by `KVNE::Update()`.

| Variable | Default |
|---|---:|
| `Color::colorR` | `0` |
| `Color::colorG` | `0` |
| `Color::colorB` | `0` |
| `Color::Alpha` | `255` |

Each channel accepts values from 0 to 255.

Example:

```cpp
KVNE::Color::colorR = 30;
KVNE::Color::colorG = 30;
KVNE::Color::colorB = 45;
KVNE::Color::Alpha = 255;
```

## 9. Drawing API

KVNE provides basic 2D drawing functions through:

```cpp
KVNE::Draw
```

All drawing functions should be called between `KVNE::Update()` and `KVNE::Render()`.

### 9.1 Drawing Color

The current drawing functions use `KVNE::MainRectColor` as their shared drawing color.

| Variable | Default |
|---|---:|
| `MainRectColor::colorR` | `0` |
| `MainRectColor::colorG` | `0` |
| `MainRectColor::colorB` | `0` |
| `MainRectColor::Alpha` | `255` |

Example:

```cpp
KVNE::MainRectColor::colorR = 255;
KVNE::MainRectColor::colorG = 100;
KVNE::MainRectColor::colorB = 50;
KVNE::MainRectColor::Alpha = 255;
```

Color channels are clamped to the range 0–255 when applied.

**Note:** All current drawing primitives share this color. Individual per-object colors are not implemented yet.

### 9.2 Point

Draws a single pixel at the specified coordinates.

Syntax:

```cpp
KVNE::Draw::Point(x, y);
```

Example:

```cpp
KVNE::Draw::Point(100, 100);
```

### 9.3 Line

Draws a line between two points.

Syntax:

```cpp
KVNE::Draw::Line(x1, y1, x2, y2);
```

Example:

```cpp
KVNE::Draw::Line(100, 100, 300, 200);
```

### 9.4 Horizontal Line

Draws a horizontal line.

Syntax:

```cpp
KVNE::Draw::HorizontalLine(x, y, width);
```

Example:

```cpp
KVNE::Draw::HorizontalLine(100, 200, 300);
```

### 9.5 Vertical Line

Draws a vertical line.

Syntax:

```cpp
KVNE::Draw::VerticalLine(x, y, height);
```

Example:

```cpp
KVNE::Draw::VerticalLine(200, 100, 300);
```

### 9.6 Filled Rectangle

Draws a filled rectangle.

Syntax:

```cpp
KVNE::Draw::Rectangle(x, y, width, height);
```

Example:

```cpp
KVNE::Draw::Rectangle(100, 100, 200, 120);
```

### 9.7 Rectangle Outline

Draws only the boundary of a rectangle.

Syntax:

```cpp
KVNE::Draw::RectangleBound(x, y, width, height);
```

Example:

```cpp
KVNE::Draw::RectangleBound(350, 100, 200, 120);
```

### 9.8 Circle

Draws the outline of a circle using its center coordinates and radius.

Syntax:

```cpp
KVNE::Draw::Circle(x, y, radius);
```

Example:

```cpp
KVNE::Draw::Circle(400, 300, 60);
```

### 9.9 Filled Circle

Draws a filled circle.

Syntax:

```cpp
KVNE::Draw::FilledCircle(x, y, radius);
```

Example:

```cpp
KVNE::Draw::FilledCircle(550, 300, 60);
```

### 9.10 Drawing API Reference

| Function | Description |
|---|---|
| `Point(x, y)` | Draws one pixel |
| `Line(x1, y1, x2, y2)` | Draws a line |
| `HorizontalLine(x, y, width)` | Draws a horizontal line |
| `VerticalLine(x, y, height)` | Draws a vertical line |
| `Rectangle(x, y, w, h)` | Draws a filled rectangle |
| `RectangleBound(x, y, w, h)` | Draws a rectangle outline |
| `Circle(x, y, radius)` | Draws a circle outline |
| `FilledCircle(x, y, radius)` | Draws a filled circle |

**Coordinate System:** The origin `(0, 0)` is at the top-left corner of the window. X increases towards the right, and Y increases downwards.

## 10. Application Loop

KVNE provides the following application functions:

| Function | Description |
|---|---|
| `KVNE::Init()` | Initializes SDL and creates the window and renderer |
| `KVNE::Running()` | Processes events and checks whether the application should continue |
| `KVNE::Update()` | Clears the current frame using the configured background color |
| `KVNE::Render()` | Presents the rendered frame |
| `KVNE::cleanup()` | Releases SDL resources |

Recommended frame structure:

```cpp
while(KVNE::Running()){
    KVNE::Update();

    // Drawing commands go here

    KVNE::Render();
}
```

Call `KVNE::cleanup()` after the loop.

### Complete Drawing Example

```cpp
#include "KVNE_renderer.h"

int main(){

    KVNE::Window::name = "KVNE Drawing Test";
    KVNE::Window::width = 800;
    KVNE::Window::height = 600;

    if(!KVNE::Start::Init()){
        return -1;
    }

    // Drawing Color
    KVNE::MainRectColor::colorR = 255;
    KVNE::MainRectColor::colorG = 100;
    KVNE::MainRectColor::colorB = 50;

    while(KVNE::Running()){
        KVNE::Update();

        KVNE::Draw::Point(50, 50);
        KVNE::Draw::Line(100, 100, 300, 200);

        KVNE::Draw::HorizontalLine(100, 250, 200);
        KVNE::Draw::VerticalLine(350, 100, 150);

        KVNE::Draw::Rectangle(10, 100, 40, 60);
        KVNE::Draw::RectangleBound(100, 200, 50, 50);

        KVNE::Draw::Circle(450, 200, 50);
        KVNE::Draw::FilledCircle(600, 200, 50);

        KVNE::Render();
    }

    KVNE::cleanup();
}
```

## 11. About and License

KVNE provides the following information functions:

```cpp
KVNE::About::Engine();
KVNE::About::License();
KVNE::About::LibrariesUsed();
```

The project uses the MIT License. SDL2 is listed with its zlib license.

Refer to the repository's `LICENSE` file and SDL2's license notice for the complete license terms.

## 12. Current Limitations

KVNE is still under development.

- Current helper code uses Windows API.
- Drawing functions currently share one global drawing color.
- Individual object colors are not implemented yet.
- Drawing currently provides basic 2D primitives.
- Changing window and renderer configuration after initialization does not automatically apply those changes.
- Additional visual-novel features are planned but are not yet documented as implemented.

---

**KiiZExd Visual Novel Engine (KVNE)**  
*Developed by PSKiNGxd*