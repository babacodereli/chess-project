# Custom Chess Engine with Portals

A highly customizable, terminal-based Chess Engine written in **C++20**. This project goes beyond standard chess rules by allowing users to define custom board sizes, new piece types, and unique gameplay mechanics like **teleportation portals** via JSON configuration files.

## 🚀 Features

* **Data-Driven Design:** Everything from board size to piece movement is defined in external JSON files.
* **Portal System:** Unique mechanics featuring teleportation tiles with configurable cooldowns and specific entry/exit points.
* **Custom Pieces:** Create entirely new pieces with custom movement patterns (L-shape, diagonal limits, etc.) without recompiling.
* **Move Validation:** Robust logic to validate moves, checking path clearance and movement rules.
* **Colored Console UI:** Features ANSI color codes for a clear, readable terminal interface.
* **Undo Functionality:** Built-in support to revert moves during gameplay.

## 🛠️ Prerequisites

To build and run this project, you need:

* **C++ Compiler:** Must support **C++20** (e.g., GCC 10+, Clang 10+).
* **Make:** For build automation.
* **curl:** Required to download the JSON dependency automatically.

## 📦 Build & Installation

This project includes a `Makefile` that handles dependency management and compilation automatically.

1.  **Clone the repository:**
    ```bash
    git clone [https://github.com/your-username/your-repo-name.git](https://github.com/your-username/your-repo-name.git)
    cd your-repo-name
    ```

2.  **Build the project:**
    Run the following command to download dependencies (`nlohmann/json`) and compile the source code:
    ```bash
    make
    ```

## 🎮 How to Play

### Running the Game
You can start the game using the predefined Make targets:

* **Standard Game:** Runs with the default chess configuration.
    ```bash
    make run
    ```
* **Custom Scenarios:** Runs with custom pieces example.
    ```bash
    make custom_pieces
    ```

### Controls
The game uses a coordinate-based command system via the terminal. Coordinates are in `x,y` format.

* **Move a Piece:**
    Use the `move` command followed by the start and end coordinates.
    ```text
    move <from_x>,<from_y> <to_x>,<to_y>
    ```
    *Example:* `move 0,1 0,3` (Moves the piece at 0,1 to 0,3)

* **Undo Move:**
    Revert the last move.
    ```text
    undo
    ```

* **Quit:**
    Exit the game.
    ```text
    quit
    ```

## ⚙️ Configuration (JSON)

You can customize the game by editing files in the `data/` directory. The engine supports:
* **Game Settings:** Board dimensions, turn limits.
* **Pieces:** Movement vectors, special abilities (castling, etc.), and initial positions.
* **Portals:** Entry/Exit coordinates and cooldown durations.

## 📂 Project Structure

* `src/`: Source code (`.cpp` files).
* `include/`: Header files (`.hpp` files).
* `data/`: Configuration files (`.json`).
* `bin/`: Compiled executables.
* `third_party/`: External libraries (managed automatically).

## 🧹 Cleaning Up

To clean build artifacts and object files:
```bash
make clean
