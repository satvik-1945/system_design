# Flyweight

> Use sharing to support large numbers of fine-grained objects efficiently.

**Interview frequency:** Low. Asked when prompts mention rendering many similar things (text glyphs, game tiles, particles).

---

## Intent

You have millions of objects, each largely identical. Storing one full object per instance wastes memory. Flyweight separates **intrinsic** state (shared across instances, immutable) from **extrinsic** state (per-instance, passed in by the caller). The intrinsic part lives once; the extrinsic part stays with the caller.

## Real-world analogy

A book has many `'a'` glyphs. The font's "a" character has the same shape every time — store it once. The position on the page is per-instance — supply it when drawing.

## Key idea

```cpp
class Glyph {                       // flyweight (intrinsic)
    char        char_;
    std::string font_;
public:
    void draw(int x, int y) const;  // extrinsic state passed in
};

class GlyphFactory {
    std::map<std::pair<char, std::string>, std::unique_ptr<Glyph>> pool_;
public:
    const Glyph& get(char c, const std::string& font);
};
```

## When to use

- Many objects, mostly identical
- Memory is the bottleneck
- The shared state is genuinely immutable

## Pattern collisions

- **vs Singleton** — Singleton has *one* instance globally. Flyweight has *one per equivalence class* of intrinsic state.
- **vs Prototype** — Prototype copies. Flyweight shares.

## Code

See [`flyweight.cpp`](flyweight.cpp).
