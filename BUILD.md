# Building and Running the Code

All examples in this course are written in **C++17** and use only the standard library. There are no external dependencies.

## Prerequisites

You need a C++17-capable compiler:

- **macOS:** `clang++` ships with Xcode Command Line Tools (`xcode-select --install`)
- **Linux:** `g++` 7 or newer (`sudo apt install build-essential` on Ubuntu)
- **Windows:** MSVC 2017+ (Visual Studio), or MinGW-w64 / WSL with `g++`

Check your version:

```bash
g++ --version       # any 7.x or newer is fine
clang++ --version   # any 5.x or newer is fine
```

## Standalone single-file examples (most pattern chapters)

Every pattern chapter ships a single self-contained `.cpp` file. Compile and run with:

```bash
g++ -std=c++17 -O2 -Wall -Wextra path/to/file.cpp -o out && ./out
```

For example, to run the Singleton chapter's code:

```bash
cd lld/02_creational/01_singleton
g++ -std=c++17 -O2 -Wall -Wextra singleton.cpp -o singleton && ./singleton
```

If your compiler is `clang++`, just swap the binary:

```bash
clang++ -std=c++17 -O2 -Wall -Wextra singleton.cpp -o singleton && ./singleton
```

## Multi-file interview problems

The `lld/05_interview_problems/` folders contain real, multi-file projects (Parking Lot, Chess, Splitwise, etc.). Each one ships a tiny `Makefile`. Just `cd` in and run:

```bash
cd lld/05_interview_problems/01_parking_lot
make           # builds ./app
./app          # runs the demo driver
make clean     # removes build artifacts
```

## Recommended compile flags

For learning, you want loud warnings. Treat them as the cheapest senior code reviewer you'll ever have.

```bash
-std=c++17 -O2 -Wall -Wextra -Wpedantic -Wshadow -Wnon-virtual-dtor
```

For debugging:

```bash
-std=c++17 -O0 -g -fsanitize=address,undefined
```

## Why C++17 specifically

We use a few C++17 conveniences throughout the course:

- `std::optional` — for "maybe a value" return types (used heavily in Splitwise, Inventory)
- `std::variant` — sum types for typed messages (Mediator, Chain of Responsibility)
- structured bindings (`auto [a, b] = ...`) — readable map iteration
- `if constexpr` — sparingly, for type-dispatched logic
- inline `static` data members — for cleaner Singletons

None of these are required to *understand* a pattern. If you compile with C++14 or even C++11, you can adapt nearly every example with minor edits.

## A note on `using namespace std;`

You will see `using namespace std;` in several examples. In production code that is a code smell — it pollutes the global namespace and can cause subtle name collisions. We use it here because the focus of every example is the *design pattern*, not namespace hygiene, and the shorter code is easier to read on a screen during interview prep. In the multi-file interview problems we are stricter and qualify with `std::`.

## Troubleshooting

**`error: 'optional' is not a member of 'std'`**
Your compiler is not in C++17 mode. Add `-std=c++17`.

**`undefined reference to vtable for ...`**
You declared a virtual destructor in a header but didn't define it. Either inline it (`virtual ~Foo() = default;`) or define it in the corresponding `.cpp`.

**`make: command not found`**
Install `make`. On macOS it ships with Xcode CLT. On Ubuntu, `sudo apt install make`.
