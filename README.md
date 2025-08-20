# Modern Tetris (C++ & SFML)

A modern remake of the timeless classic **Tetris**, built from scratch in **C++** with **SFML 2.5.1**.  
This project recreates the core mechanics of the original game while adding a functional menu, smooth controls, and a clean code structure — fully commented for learning purposes.

---

##  About the Game

**Tetris** is a tile-matching puzzle game originally designed by Alexey Pajitnov in 1984.  
The objective is simple yet addictive: **fit falling blocks (Tetrominoes) into complete lines**.  

- The playfield is a **10×20 grid**.  
- **Tetrominoes** (shapes made of 4 blocks) fall from the top one by one.  
- Players can **move**, **rotate**, and **drop** the pieces.  
- When a horizontal line is filled, it **disappears**, awarding points.  
- The game ends when new pieces can no longer enter the grid.  

This project follows the **classic rules of Tetris** with some quality-of-life updates (smooth input handling, scoring, menus).

---

## Features
-  Classic Tetris gameplay loop  
-  7 Tetromino types with rotation logic  
-  Line clearing & scoring system  
-  Increasing difficulty over time  
-  Menu system with:
  - **Play**
  - **Settings**
  - **Instructions**
-  Colorful grid rendering with SFML  
-  Fully commented code for learning  

---

## Controls
| Key        | Action              |
|------------|---------------------|
| **← / →**  | Move piece left/right |
| **↓**      | Soft drop (faster descent) |
| **↑**      | Rotate piece |
| **Space**  | Hard drop (instant place) |
| **P**      | Pause the game |
| **Esc**    | Quit game |

---

## Requirements
- C++17 or later  
- [SFML 2.5.1](https://www.sfml-dev.org/download.php)  
- CMake (optional, for Linux/macOS builds)  

---

##  Build Instructions

###  Windows (Visual Studio)
1. Install **SFML 2.5.1** and link it in your project.  
2. Clone this repository:
   ```bash
   git clone https://github.com/YOUR-USERNAME/tetris-sfml.git
   cd tetris-sfml
