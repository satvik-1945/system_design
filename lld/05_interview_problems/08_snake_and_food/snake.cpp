// Snake & Food — single-file demo.
//
// Build:  g++ -std=c++17 -O2 -Wall snake.cpp -o snake && ./snake

#include <deque>
#include <iostream>
#include <random>
#include <string>
#include <vector>

enum class Direction { Up, Down, Left, Right };
struct Cell { int r, c; bool operator==(const Cell& o) const { return r == o.r && c == o.c; } };
enum class Status { InProgress, GameOver };

class Snake {
    std::deque<Cell> body_;
public:
    explicit Snake(Cell start) { body_.push_front(start); }
    Cell head() const { return body_.front(); }
    bool contains(Cell c, bool ignoreTail = false) const {
        size_t end = ignoreTail && body_.size() > 1 ? body_.size() - 1 : body_.size();
        for (size_t i = 0; i < end; ++i) if (body_[i] == c) return true;
        return false;
    }
    // Move head to newHead; if `grow`, keep the tail.
    void advance(Cell newHead, bool grow) {
        body_.push_front(newHead);
        if (!grow) body_.pop_back();
    }
    const std::deque<Cell>& body() const { return body_; }
};

class Board {
    int w_, h_;
public:
    Board(int w, int h) : w_(w), h_(h) {}
    int w() const { return w_; }
    int h() const { return h_; }
    bool contains(Cell c) const {
        return c.r >= 0 && c.r < h_ && c.c >= 0 && c.c < w_;
    }
};

class Game {
    Board   board_;
    Snake   snake_;
    Cell    food_;
    Status  status_ = Status::InProgress;
    std::mt19937 rng_;

    void placeFood() {
        std::uniform_int_distribution<int> dr(0, board_.h() - 1);
        std::uniform_int_distribution<int> dc(0, board_.w() - 1);
        for (int tries = 0; tries < 1000; ++tries) {
            Cell c{dr(rng_), dc(rng_)};
            if (!snake_.contains(c)) { food_ = c; return; }
        }
        status_ = Status::GameOver;   // board full = win-ish
    }

public:
    Game(int w, int h, unsigned seed = 42)
        : board_(w, h), snake_({h / 2, w / 2}), rng_(seed) { placeFood(); }

    bool tick(Direction d) {
        if (status_ != Status::InProgress) return false;
        Cell h = snake_.head();
        switch (d) {
            case Direction::Up:    h.r -= 1; break;
            case Direction::Down:  h.r += 1; break;
            case Direction::Left:  h.c -= 1; break;
            case Direction::Right: h.c += 1; break;
        }
        if (!board_.contains(h)) { status_ = Status::GameOver; return false; }
        bool grow = (h == food_);
        if (snake_.contains(h, /*ignoreTail*/!grow)) { status_ = Status::GameOver; return false; }
        snake_.advance(h, grow);
        if (grow) placeFood();
        return true;
    }

    void print() const {
        for (int r = 0; r < board_.h(); ++r) {
            for (int c = 0; c < board_.w(); ++c) {
                Cell cur{r, c};
                if (snake_.head() == cur)        std::cout << 'H';
                else if (snake_.contains(cur))   std::cout << '#';
                else if (food_ == cur)           std::cout << '*';
                else                              std::cout << '.';
            }
            std::cout << '\n';
        }
        std::cout << "len=" << snake_.body().size() << '\n';
    }

    Status status() const { return status_; }
};

int main() {
    Game g(8, 6);
    g.print();
    Direction script[] = {
        Direction::Right, Direction::Right, Direction::Down, Direction::Down,
        Direction::Right, Direction::Up, Direction::Up,
        Direction::Left, Direction::Left, Direction::Down,
    };
    for (auto d : script) {
        if (!g.tick(d)) break;
    }
    std::cout << "\nFinal:\n";
    g.print();
    std::cout << "status: " << (g.status() == Status::GameOver ? "GAME OVER" : "in progress") << '\n';
}
