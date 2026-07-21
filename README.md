# 🎮 Advanced CLI Tic-Tac-Toe

A feature-rich, terminal-based Tic-Tac-Toe game written in C. Play casual matches against a friend, compete in multi-game tournament series, or test your skills against a dynamic computer AI ranging from a casual Easy mode to an mathematically unbeatable Hard mode.

## ✨ Features

* **Tournament / Series Mode:** Play a custom number of matches (e.g., Best-of-3, Best-of-5). The game tracks wins, losses, and draws across the entire series and declares a final champion.
* **Fair-Play Alternating Turns:** In series mode, players automatically alternate who gets to go first (play as 'X') in each subsequent match to ensure a completely fair competition.
* **Local Multiplayer (1v1):** Play against a friend locally on the same machine.
* **Single Player vs AI:** Challenge the computer, which can dynamically adapt to playing as either 'X' (going first) or 'O' (going second).
* **3 AI Difficulty Levels:**
  * 🟢 **Easy:** The AI grabs immediate winning moves if it sees them, but otherwise plays randomly. Great for a casual game.
  * 🟡 **Medium:** The AI actively blocks your winning moves, fights for the center of the board, and tries to win.
  * 🔴 **Hard:** Powered by the **Minimax Algorithm**, the AI calculates every possible future outcome of the game. It is literally unbeatable—the best you can hope for is a draw!
* **Input Validation:** Prevents players from overwriting existing moves or entering invalid board positions.

## 🚀 Getting Started

### Prerequisites
You will need a C compiler installed on your system (such as `gcc` or `clang`).

### Compilation & Execution

1. Clone or download the source code file (e.g., `tictactoe.c`).
2. Open your terminal or command prompt and navigate to the directory containing the file.
3. Compile the code:
   ```bash
   gcc tictactoe.c -o tictactoe

```

4. Run the compiled executable:
* **On Windows:**
```cmd
tictactoe.exe

```


* **On Linux / Mac:**
```bash
./tictactoe

```





> **Note for Linux/Mac Users:** This code currently uses `system("cls")` to clear the terminal screen, which is a Windows command. Before compiling on a Unix-based system, you can open the code and replace all instances of `system("cls")` with `system("clear")` for the best visual experience.

## 🕹️ How to Play

The game board is represented by a 3x3 grid, numbered 1 through 9:

```text
1  2  3 
4  5  6 
7  8  9 

```

1. **Start the Game:** Run the program and select your game mode (1v1 or vs Computer).
2. **Setup the Series:** Enter player names and decide how many matches you want to play in your series.
3. **Make a Move:** When it is your turn, enter the number (1-9) corresponding to the empty block where you want to place your mark (X or O).
4. **Winning a Match:** The first player to get 3 of their marks in a row (horizontally, vertically, or diagonally) wins the match.
5. **Winning the Series:** Play through the designated number of matches. The player with the most match victories at the end is crowned the Series Champion!

## 🧠 Under the Hood: The Minimax Algorithm

The Hard difficulty utilizes **Minimax**, a recursive decision-making algorithm deeply rooted in game theory.

Whenever it is the computer's turn, it acts as a simulator. It plays out every possible sequence of legal moves until the end of the game. It assigns a positive score if it finds a path where it wins, a negative score if the player wins, and zero for a draw. Assuming the human player will also play perfectly, it works backward up the "game tree" to select the exact move that minimizes the human's chances while maximizing its own.
