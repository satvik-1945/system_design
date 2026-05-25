# Problem 8 — Snake and Food

> Design the classic Snake game.

A turn-based game with a moving body, a board with walls, and randomly placed food. The interviewer is checking: do you model the snake as a deque of cells? Do you cleanly handle game-over conditions?

---

## Step 1 — Clarify requirements

- "Board size?" — Configurable (W × H).
- "Wrap-around walls or solid?" — Solid for v1; mention wrap as a follow-up.
- "Game over?" — Hit wall OR hit own body.
- "Food?" — One piece at a time. New food appears when eaten.
- "Speed-up?" — Out of scope; fixed pace.

## Step 2 — Entities

- `Direction` enum.
- `Cell` (row, col).
- `Snake` — a deque of cells (head at front).
- `Food` — single cell.
- `Board` — width, height.
- `Game` — orchestrates ticks; checks collisions.
- `Player` (interface) — produces a direction each tick. `ScriptedPlayer` for the demo.

## Step 3 — Class diagram

```mermaid
classDiagram
    class Game {
        -board, snake, food, direction
        -status : Status
        +tick(dir)
    }
    class Snake {
        -body : deque~Cell~
        +head() Cell
        +grow(c)
        +move(c)
        +contains(c) bool
    }
    class Board {
        -w, h
        +contains(c) bool
    }
    class Player {
        <<interface>>
        +nextDirection() Direction
    }
    Game *-- Snake
    Game *-- Board
    Game --> Player
```

## Patterns
- **State** is light here (Status enum). Could promote to State if more modes (paused, level-up).
- **Strategy** for `Player`.
- **Observer** for score updates (out of scope).

## Step 7 — Follow-ups

- Wrap-around walls — `Board::wrap(c)` instead of game over.
- Multiple food types (special items, growth multipliers).
- Multiplayer — multiple snakes, collisions between them.
- AI snake — a `Player` that does BFS to the food.
