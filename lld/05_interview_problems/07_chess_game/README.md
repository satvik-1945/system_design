# Problem 7 — Chess Game

> Design a chess game (focus on the **piece movement model**, not on AI or full FIDE rules).

The interviewer is grading: did you model the piece hierarchy cleanly? Did you keep the move-validation logic on the *piece* (open-closed) instead of in a giant switch statement?

For the time-budgeted version of this problem, scope it to: 8x8 board, the 6 piece types, basic legal moves per piece (without check, en-passant, castling, promotion). Mention the rest as follow-ups.

---

## Step 1 — Clarify requirements

- "Standard 8x8 board?" → **Yes.**
- "All FIDE rules including check, checkmate, castling, en-passant, promotion, draw conditions?" → **Out of scope for v1. Implement basic per-piece legal moves; mention the rest as extensions.**
- "Move history, save/restore, replay?" → Out of scope for v1; structure makes it straightforward to add.
- "AI?" → Out of scope; player is just a `Player` interface.

## Step 2 — Actors

- **Player** — owns one color, makes moves.
- **Game** — orchestrates turns, validates moves, declares game state.

## Step 3 — Entities

- `Color` enum — `White`, `Black`.
- `Piece` (abstract) — `King`, `Queen`, `Rook`, `Bishop`, `Knight`, `Pawn`.
  - Each piece knows whether `(from, to)` is a legal move on a given board.
- `Board` — 8x8 grid of `Piece*` (with ownership via `unique_ptr<Piece>` cells).
- `Move` — `(from, to)` with optional captured piece reference for undo.
- `Game` — owns board, players, current turn; runs the move loop.
- `Player` — `nextMove(board)`; `ScriptedPlayer` for the demo.

## Step 4 — Class diagram

```mermaid
classDiagram
    class Piece {
        <<abstract>>
        -color
        -hasMoved : bool
        +color() Color
        +symbol() char*
        +canMove(b, from, to) bool
    }
    class King
    class Queen
    class Rook
    class Bishop
    class Knight
    class Pawn

    class Board {
        -cells : Piece[8][8]
        +at(pos) Piece
        +move(from, to) bool
        +place(pos, piece)
    }

    class Move
    class Game {
        -board : Board
        -players : Player[2]
        -turn : Color
        +playTurn() bool
        +status() Status
    }
    class Player {
        <<interface>>
        +nextMove(b) Move
    }

    Piece <|-- King
    Piece <|-- Queen
    Piece <|-- Rook
    Piece <|-- Bishop
    Piece <|-- Knight
    Piece <|-- Pawn
    Game *-- Board
    Game --> Player
```

## Step 5 — Patterns + principles

- **Strategy / Polymorphism** — each piece owns its own `canMove`. Adding a new piece (Fairy chess) is one new class. **OCP** in action.
- **Template Method (light)** — `Piece::canMove` could enforce skeleton (`isOnBoard && !sameColorTarget && pieceSpecificRules`). We inline this for brevity.
- **Strategy** — `Player` is a strategy: human, scripted, AI.
- **Command** — each `Move` is a command; we'd extend with `execute / undo` if undo were in scope.
- **Composite (slight)** — board is a composite of pieces, but conceptually flat 8x8.

Principles:
- **OCP** — moving a piece's rules into the piece itself. The board doesn't know about `Knight`'s L-shape.
- **DIP** — `Game` depends on `Player` interface, not concrete classes.

## Step 6 — Code

Files: `color.h`, `position.h`, `piece.h/cpp`, `pieces/*.h/cpp` consolidated as `pieces.h/cpp` for brevity, `board.h/cpp`, `player.h/cpp`, `game.h/cpp`, `main.cpp`, `Makefile`.

We bundle all 6 piece classes into one pair of files to keep the project compact.

## Step 7 — Follow-ups

- **"Add check / checkmate."** → After every move, scan whether the moving side's king is attacked by any opponent piece (`Board::isInCheck(color)`). Reject moves that leave own king in check. Checkmate = in check AND no legal move escapes it.
- **"Castling."** → King's `canMove` allows ±2 columns when neither king nor rook has moved, the squares between are empty, and none are attacked.
- **"En-passant."** → Pawn tracks "two-square advance last turn"; opponent pawn's `canMove` allows diagonal capture into the empty square.
- **"Promotion."** → After a pawn reaches the last rank, replace with chosen piece (Queen by default).
- **"Move history / undo."** → `Move` carries the captured piece; `Board::unmove(Move)` restores both squares.
- **"AI."** → Add `MinimaxPlayer` implementing `Player`; existing `Game` loop unchanged.
- **"PGN parsing / export."** → Add a `PgnParser` class; not part of `Game`.
