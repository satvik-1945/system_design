# Problem 6 — Tic-Tac-Toe

> Design a tic-tac-toe game.

The simplest of the game-design problems. The interviewer is checking whether you can model a turn-based game cleanly: clear separation between board, players, game state, and win/draw detection.

---

## Step 1 — Clarify requirements

- "Board size?" → **3x3 by default; design so N x N is trivial.**
- "Players?" → **Two human players, X and O. Design so a Computer player could be plugged in.**
- "Win condition?" → **Any row / column / diagonal filled with same mark.**
- "Draw?" → **Yes — board full, no winner.**
- "Move history / undo?** → Out of scope for v1, but `Move` is a class so it's easy to add later.**

## Step 2 — Actors

- **Player** — makes a move.
- **Game** — orchestrates turns, detects win/draw.

## Step 3 — Entities

- `Board` — N x N grid of `Mark { Empty, X, O }`.
- `Player` (interface) — `nextMove(board)`.
- `HumanPlayer`, `RandomComputerPlayer` (bonus).
- `Game` — owns board, players, current turn; checks win/draw.
- `GameStatus` enum — `InProgress`, `XWins`, `OWins`, `Draw`.
- `Move` — `(row, col, Mark)`.

## Step 4 — Class diagram

```mermaid
classDiagram
    class Game {
        -board : Board
        -players : Player[2]
        -turn : int
        -status : GameStatus
        +playTurn() Move
        +status() GameStatus
        +board() Board
    }
    class Board {
        -size : int
        -grid : Mark[][]
        +place(r, c, m) bool
        +winner() Mark
        +isFull() bool
    }
    class Player {
        <<interface>>
        +nextMove(b) Move
    }
    class HumanPlayer
    class RandomComputerPlayer

    Game *-- Board
    Game --> Player
    Player <|.. HumanPlayer
    Player <|.. RandomComputerPlayer
```

## Step 5 — Patterns + principles

- **Strategy** — `Player` is a strategy: `HumanPlayer`, `RandomComputerPlayer`, future `MinimaxComputerPlayer`. New AI = new class.
- **State** (light) — `GameStatus` is an enum; we don't need full State pattern for 4 states.
- **OCP** — adding a 4-in-a-row Connect-4 mode is a new `Board` subclass + new win-checker; existing classes unchanged.

## Step 6 — Code

Files: `mark.h`, `board.h/cpp`, `player.h/cpp`, `game.h/cpp`, `main.cpp`, `Makefile`.

## Step 7 — Follow-ups

- **"How would you add an unbeatable AI?"** → New `MinimaxPlayer` implementing `Player`. Existing classes don't change.
- **"Undo?"** → Push `Move`s to a stack; `undo()` pops the last and clears that cell, decrements turn.
- **"4x4? 5x5?"** → `Board` already takes `size` in constructor. Win checker scans rows/cols/diagonals; works for any N.
- **"Online multiplayer?"** → Add `NetworkPlayer` whose `nextMove()` blocks on a socket. Existing `Game` loop unchanged.
- **"Replays?"** → Persist the move list. To replay, instantiate a `Game` and apply moves in order.
