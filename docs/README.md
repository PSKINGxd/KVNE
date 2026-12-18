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

    KVNE::Init();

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
3. Call `KVNE::Init()`.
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

Configure these before `KVNE::Init()`.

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

These values are used during renderer creation.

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

Drawing functions are available through `KVNE::Draw`.

### Filled Rectangle

```cpp
KVNE::Draw::Rectangle(x, y, width, height);
```

Draws a filled rectangle.

Example:

```cpp
KVNE::Draw::Rectangle(100, 100, 200, 120);
```

### Rectangle Outline

```cpp
KVNE::Draw::RectangleBound(x, y, width, height);
```

Draws only the rectangle boundary.

Example:

```cpp
KVNE::Draw::RectangleBound(350, 100, 200, 120);
```

### Rectangle Color

Both rectangle functions currently use `KVNE::MainRectColor`.

| Variable | Default |
|---|---:|
| `MainRectColor::colorR` | `0` |
| `MainRectColor::colorG` | `0` |
| `MainRectColor::colorB` | `0` |
| `MainRectColor::Alpha` | `255` |

Example:

```cpp
KVNE::MainRectColor::colorR = 220;
KVNE::MainRectColor::colorG = 70;
KVNE::MainRectColor::colorB = 70;
KVNE::MainRectColor::Alpha = 255;
```

Set the color before drawing the rectangles that should use it.

## 10. Application Loop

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

    // Drawing commands

    KVNE::Render();
}
```

Call `KVNE::cleanup()` after the loop.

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
- Initialization currently does not return a success/failure value.
- Drawing currently supports filled rectangles and rectangle outlines.
- Changing window and renderer configuration after initialization does not automatically apply those changes.
- Additional visual-novel features are planned but are not yet documented as implemented.