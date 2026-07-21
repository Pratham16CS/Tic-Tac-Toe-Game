# 🎮 CLI Tic-Tac-Toe (with Minimax AI)

A classic, interactive, and terminal-based Tic-Tac-Toe game written in C. Play locally against a friend, or challenge the built-in computer AI ranging from a casual Easy mode to an unbeatable Hard mode powered by the Minimax algorithm.

## ✨ Features

* **Local Multiplayer (1v1):** Play against a friend on the same computer.
* **Single Player vs AI:** Test your skills against the computer.
* **Dynamic AI Difficulty Levels:**
  * 🟢 **Easy:** The AI tries to grab immediate wins but otherwise plays randomly. Great for a casual game.
  * 🟡 **Medium:** The AI actively blocks your winning moves and fights for the center of the board.
  * 🔴 **Hard:** Powered by the **Minimax algorithm**, the AI calculates every possible future outcome. It is mathematically unbeatable—the best you can hope for is a draw!
* **Input Validation:** Prevents players from overwriting existing moves or entering invalid board positions.

## 🚀 Getting Started

### Prerequisites
You need a C compiler installed on your system (such as `gcc`).

### Compilation & Execution

1. Clone or download the source code file (e.g., `tictactoe.c`).
2. Open your terminal or command prompt and navigate to the directory containing the file.
3. Compile the code using gcc:
   ```bash
   gcc tictactoe.c -o tictactoe

```

4. Run the executable:
* **On Windows:**
```cmd
tictactoe.exe

```


* **On Linux / Mac:**
```bash
./tictactoe

```




*(Note: The code currently uses `system("cls")` to clear the screen, which is native to Windows. If you are on Linux/Mac, you may want to change `system("cls")` to `system("clear")` in the source code before compiling).*

## 🕹️ How to Play

The game board is represented by a 3x3 grid, numbered 1 through 9:

```text
1  2  3 
4  5  6 
7  8  9 

```

1. Select your game mode from the main menu.
2. When it is your turn, enter the number (1-9) corresponding to the empty block where you want to place your mark (X or O).
3. The first player to get 3 of their marks in a row (horizontally, vertically, or diagonally) wins.
4. If all 9 squares are filled and no player has 3 in a row, the game is a draw.

## 🧠 Under the Hood: Hard Mode AI

The Hard difficulty utilizes the **Minimax Algorithm**, a recursive decision-making algorithm common in game theory.
Before making a move, the AI simulates every possible sequence of moves until the end of the game. It scores a `+10` if it finds a path where it wins, a `-10` if the player wins, and a `0` for a draw. It assumes the human player will also play perfectly, and works backward to choose the move that minimizes the player's chances while maximizing its own.
