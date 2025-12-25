
---

# Voxel Space

![Preview](screenshots/preview.png)

A lightweight Voxel rendering engine written in **C** using **SDL2**, **GLEW**, and the [dos-like framework](https://github.com/mattiasgustavsson/dos-like).

## 🛠 Installation & Setup

This project requires external graphics libraries. Follow the steps below based on your operating system.

### 1. Prerequisites

#### **macOS (via Homebrew)**

```bash
brew install sdl2 glew
```

#### **Ubuntu/Debian**

```bash
sudo apt-get install libsdl2-dev libglew-dev
```

#### **Arch Linux**

```bash
sudo pacman -S sdl2 glew
```

---

### 2. Compilation and Execution

Open your terminal in the project directory and run:

```bash
make
make run

```

---

## 🔧 Troubleshooting

### macOS Note

If you receive a `GL/glew.h` missing error, ensure you include the include/lib paths in your compiler flags:

```bash
-I/opt/homebrew/include -L/opt/homebrew/lib

```

### VS Code Note

If you're using VS Code and the editor doesn't recognize **SDL2**, press `cmd+shift+p` and select `C/C++: Edit Configurations (JSON)`, then add the following to your `includePath`:

```json
"includePath": [
    "${workspaceFolder}/**",
    "/opt/homebrew/include/SDL2"
]

```
