# 🎮 The Impossible Tic-Tac-Toe (C++)

A robust, command-line implementation of the classic Tic-Tac-Toe game featuring a visually polished interface and a highly competitive rule-based AI.

## ✨ Features

* **Two Game Modes:**
    * **Single Player:** Challenge the "Impossible" AI. It utilizes a custom heuristic algorithm designed to block threats and force draws or wins.
    * **Two Player:** Play locally with a friend on the same machine.
* **Polished UI:** Uses ANSI escape codes for colored text (Red/Cyan/Green) and a clean board layout.
* **Dynamic Rendering:** The console clears between moves, creating a seamless frame-by-frame game experience rather than a scrolling history.
* **Cross-Platform:** Detects the operating system to use the correct clear screen commands (`cls` for Windows, `clear` for Linux/macOS).

## 🚀 Getting Started

### Prerequisites
You need a C++ compiler installed on your system.
* **Windows:** MinGW (g++) or Visual Studio C++ compiler.
* **Linux/macOS:** GCC (g++) or Clang.

### Installation & Compilation

1.  **Clone the repository:**
    ```bash
    git clone [https://github.com/yourusername/impossible-tic-tac-toe.git](https://github.com/yourusername/impossible-tic-tac-toe.git)
    cd impossible-tic-tac-toe
    ```

2.  **Compile the code:**
    Using g++:
    ```bash
    g++ main.cpp -o tictactoe
    ```

3.  **Run the game:**
    * **Windows:**
        ```bash
        tictactoe.exe
        ```
    * **Linux/macOS:**
        ```bash
        ./tictactoe
        ```

## 🕹️ How to Play

1.  Launch the application.
2.  Select your game mode:
    * Enter `1` for Single Player.
    * Enter `2` for Two Player.
3.  The board is mapped to the number pad/keyboard numbers **1-9**:

    ```text
     1 | 2 | 3
    ---|---|---
     4 | 5 | 6
    ---|---|---
     7 | 8 | 9
    ```
4.  Enter the number corresponding to the grid space where you want to place your mark.

## 🧠 AI Logic (The "Impossible" Mode)

The Single Player mode doesn't just pick random spots. It uses a priority-based decision tree:
1.  **Win Check:** If the AI has a winning move, it takes it immediately.
2.  **Block Threat:** If the player is about to win, the AI blocks the move.
3.  **Strategic Center/Corner:** Prioritizes the center (5) and corners to control the board.
4.  **Hardcoded Traps:** Specific logic to counter "fork" strategies where the player tries to create two winning lines simultaneously.

## 📸 Screenshots

*Visual representation of the terminal output:*

```text
=============================================
       THE IMPOSSIBLE TIC-TAC-TOE            
=============================================

                     |   |    
                    1| 2 | 3  
                  ___|___|___ 
                     |   |    
                    4| X | 6  
                  ___|___|___ 
                     |   |    
                    7| 8 | O  
                     |   |    

           Enter where you want to move [1-9]: