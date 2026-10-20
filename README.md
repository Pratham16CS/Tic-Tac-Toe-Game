# 🎮 TIC-TAC-TOE — The Ultimate Terminal Showdown

<p align="center">
  <strong>Two players. Nine squares. One winner.</strong>
  <br />
  A feature-rich Tic-Tac-Toe game built in C, featuring local multiplayer, tournament-style match series, and an AI opponent with three difficulty levels.
  <br /><br />
  <img src="https://img.shields.io/badge/Language-C-A8B9CC?style=for-the-badge&logo=c&logoColor=white" alt="C" />
  <img src="https://img.shields.io/badge/Interface-CLI-222222?style=for-the-badge&logo=windows-terminal&logoColor=white" alt="Command Line Interface" />
  <img src="https://img.shields.io/badge/AI-Minimax-7C3AED?style=for-the-badge" alt="Minimax AI" />
  <img src="https://img.shields.io/badge/Compiler-GCC-00599C?style=for-the-badge&logo=gnu&logoColor=white" alt="GCC" />
</p>

---

## 🕹️ Enter the Arena

Think Tic-Tac-Toe is too simple to be competitive? Think again.

Challenge a friend in a local 1v1 showdown, play a multi-match series to determine the ultimate champion, or face a computer opponent that ranges from casually unpredictable to mathematically unbeatable.

Built entirely in **C**, this project combines fundamental programming concepts with recursive algorithms, game-state evaluation, input validation, and strategic decision-making.

No graphics engine. No external libraries. Just a terminal, a 3×3 board, and your next move.

## ✨ Features

### 🏆 Tournament-Style Match Series

- Play a custom number of consecutive matches.
- Track individual wins and draws throughout the series.
- Display the current score after every match.
- Automatically alternate which player goes first between consecutive matches.
- Declare the overall series champion once all matches are completed.

### 👥 Local Multiplayer

Challenge a friend on the same computer.

- Enter player names.
- Alternate turns between X and O.
- Compete on a shared 3×3 board.
- Win by completing a horizontal, vertical, or diagonal line.

### 🤖 Three AI Difficulty Levels

Choose your opponent's level of intelligence.

| Difficulty | Strategy | Challenge |
|---|---|---|
| 🟢 Easy | Prioritizes immediate wins, then selects a random legal move. | Casual |
| 🟡 Medium | Attempts to win, blocks immediate winning threats, and prefers the center when available. | Strategic |
| 🔴 Hard | Uses recursive Minimax to evaluate possible outcomes and choose an optimal move. | Expert |

**Hard mode is designed to be unbeatable.** In standard Tic-Tac-Toe, optimal play guarantees at least a draw for either player.

### 🔄 Adaptive AI Markers

The computer can play as either X or O, depending on the match order. Its strategy uses the appropriate computer and human markers, allowing it to evaluate moves correctly regardless of who goes first.

### 🛡️ Move Validation

The game checks whether a selected position is within the valid range and whether the square is already occupied. Invalid moves are rejected instead of overwriting existing marks.

### 📊 Live Scoreboard

Keep track of the competition as it unfolds:

- Player 1 victories
- Player 2 or computer victories
- Drawn matches
- Final series result

---

## 🎯 How to Play

### The Board

Every square is identified by a number from 1 to 9.

```text
       TIC-TAC-TOE

        |   |
      1 | 2 | 3
    ----+---+----
      4 | 5 | 6
    ----+---+----
      7 | 8 | 9
        |   |
```

Choose the number corresponding to an empty square to place your mark.

### The Objective

Get three of your marks in a straight line:

- **Horizontal:** Complete a row.
- **Vertical:** Complete a column.
- **Diagonal:** Complete either diagonal.

The first player to complete a line wins the match. If all nine squares are occupied without a winning line, the match ends in a draw.

### Game Modes

```text
=========================
      TIC-TAC-TOE
=========================
1 - Play Multiplayer (1v1)
2 - Play vs Computer
3 - Game Info

Select an option:
```

1. Select your preferred game mode.
2. Enter the player names.
3. If playing against the computer, select a difficulty level.
4. Choose the number of matches in the series.
5. Take turns selecting available squares.
6. Review the scoreboard after each match and the final results at the end.

---

## 🧠 Under the Hood: How the AI Thinks

The highlight of this project is its decision-making system. Rather than relying on a single strategy for every difficulty level, the computer uses different move-selection approaches.

### 🟢 Easy Mode — Randomized Play

Easy mode first checks whether the computer can win immediately. If it finds a winning move, it takes it. Otherwise, it chooses a random available square.

This keeps the game approachable while still allowing the computer to capitalize on obvious opportunities.

### 🟡 Medium Mode — Tactical Play

Medium mode follows a simple priority-based strategy:

1. Win immediately if a winning move exists.
2. Block the opponent if they can win on their next move.
3. Take the center square if it is available.
4. Otherwise, choose a random legal move.

It is more deliberate than Easy mode, but it does not evaluate every possible future game state.

### 🔴 Hard Mode — The Minimax Algorithm

Hard mode uses **Minimax**, a recursive search algorithm used in two-player, turn-based games.

Instead of choosing a move based only on the current board, the algorithm explores possible future moves until it reaches a win, loss, or draw.

It then evaluates those outcomes and works backward to select the best move.

#### How Minimax works

```mermaid
flowchart TD
    A["Current Board"] --> B["Generate Legal Moves"]
    B --> C["Simulate a Computer Move"]
    C --> D["Explore Human Responses"]
    D --> E{"Terminal State?"}
    E -->|No| B
    E -->|Yes| F["Evaluate Outcome"]
    F --> G["Propagate Scores Backward"]
    G --> H["Choose the Highest-Scoring Move"]

    classDef start fill:#243b53,stroke:#60a5fa,color:#ffffff
    classDef decision fill:#422006,stroke:#fbbf24,color:#ffffff
    classDef result fill:#14532d,stroke:#4ade80,color:#ffffff

    class A start
    class E decision
    class F,G,H result
```

#### Scoring the outcomes

The algorithm assigns scores to terminal states:

| Outcome | Score |
|---|---:|
| Computer wins | `10 - depth` |
| Human wins | `-10 + depth` |
| Draw | `0` |

The depth adjustment encourages the computer to win sooner and delay a loss for as long as possible.

At each level of the search:

- The computer selects the move with the **maximum** score.
- The human opponent is assumed to select the move with the **minimum** score.
- The algorithm evaluates the resulting possibilities recursively.

Because standard Tic-Tac-Toe has a small, finite game tree, the algorithm can examine all legal continuations without requiring a sophisticated optimization technique.

**The result:** If Minimax is implemented and invoked correctly, the computer cannot be forced into a loss by an optimal opponent. A draw is the best possible result for a player facing perfect play.

---

## 🛠️ Technology & Concepts

| Component | Implementation |
|---|---|
| Programming language | C |
| Standard libraries | `stdio.h`, `stdlib.h`, `time.h` |
| Randomized moves | `rand()` and `srand()` |
| AI decision-making | Rule-based heuristics and Minimax |
| Game-state evaluation | Winning-line checks and draw detection |
| Recursion | Minimax search and invalid-move retry logic |
| Match management | Loops, counters, and conditional logic |
| Memory management | Fixed-size character arrays and pointers |
| Interface | Command-line terminal |

### Core Functions

| Function | Responsibility |
|---|---|
| `board()` | Displays the current board. |
| `play()` | Reads a player's selected position. |
| `freespace()` | Validates player moves. |
| `x_0()` | Places X or O according to the turn. |
| `check()` | Detects a winning line. |
| `computer_play()` | Selects a computer move based on difficulty. |
| `find_winning_move()` | Finds an immediate winning move for a specified marker. |
| `get_random_move()` | Selects a random empty square. |
| `check_winner()` | Evaluates wins, draws, and ongoing games. |
| `minimax()` | Recursively evaluates future game states. |

---

## 🚀 Getting Started

### Prerequisites

You need:

- A C compiler, such as GCC or Clang.
- A terminal or command prompt.
- A Windows, Linux, or macOS environment.

### 1. Get the Source Code

Clone the repository:

```bash
git clone <your-repository-url>
cd <your-repository-directory>
```

Alternatively, save the source code as `tictactoe.c`.

### 2. Compile the Program

Using GCC:

```bash
gcc -std=c11 -Wall -Wextra tictactoe.c -o tictactoe
```

This command compiles the source and enables useful compiler warnings.

Some warnings may appear because certain functions accept parameters they do not currently use.

### 3. Run the Game

**Windows Command Prompt**

```cmd
tictactoe.exe
```

**Linux / macOS**

```bash
./tictactoe
```

> **Platform note:** The current source uses `system("cls")`, which is intended for Windows. To run it on Linux or macOS, replace the relevant calls with `system("clear")`. A portable terminal-clearing implementation would be preferable for a cross-platform version.

---

## 📁 Project Structure

```text
Tic-Tac-Toe/
├── tictactoe.c    # Game logic, AI, and match management
└── README.md      # Project documentation
```

The project is intentionally compact: game rules, user interaction, tournament handling, and AI logic are implemented in a single C source file.

---

## 🔬 What This Project Demonstrates

Beyond the game itself, this project provides hands-on experience with:

- **Algorithm design:** Translating game rules into executable logic.
- **Recursive problem-solving:** Exploring future states through Minimax.
- **Adversarial search:** Choosing moves against an opponent with conflicting goals.
- **State evaluation:** Distinguishing winning, losing, drawn, and ongoing games.
- **Heuristic strategies:** Making tactical decisions using immediate wins, blocks, and center preference.
- **Control flow:** Managing game loops, match progression, and player turns.
- **Input validation:** Preventing illegal board moves.

These concepts provide a practical introduction to the foundations of classical game-playing AI.

---

## 🔮 Future Enhancements

The project can be extended with:

- [ ] 🎨 A colored terminal interface with improved board formatting.
- [ ] 🌐 Cross-platform terminal handling without `system("cls")`.
- [ ] 🧠 Alpha-beta pruning for a more general-purpose game-search implementation.
- [ ] 📈 Match statistics and win-rate tracking across sessions.
- [ ] 💾 Persistent leaderboards and match history.
- [ ] ⚙️ Improved input handling for invalid characters and unexpected input.
- [ ] 🧪 Automated tests for move selection, win detection, draw detection, and AI optimality.
- [ ] 🎮 Configurable board sizes and additional game variants.

---

## 🤝 Contributing

Ideas, bug reports, and improvements are welcome.

1. Fork the repository.
2. Create a feature branch: `git checkout -b feature/your-feature`.
3. Commit your changes: `git commit -m "Add your feature"`.
4. Push your branch: `git push origin feature/your-feature`.
5. Open a pull request.

---

<p align="center">
  <strong>Can you outsmart the machine?</strong>
  <br />
  Nine squares. Infinite tactical possibilities. One perfect game.
  <br /><br />
  Built with C, logic, and a little competitive spirit.
</p>
