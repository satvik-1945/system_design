# Abstract Factory

> Provide an interface for creating families of related or dependent objects without specifying their concrete classes.

**Interview frequency:** Low overall, but specifically asked when prompts mention themes / look-and-feel / DB drivers / kit-style integrations.

---

## Intent

A regular Factory creates **one** product. Abstract Factory creates a **whole family** of products that must work together. The key insight: when you choose family A, you must use *only* A's products — mixing A's button with B's checkbox would break consistency.

## Real-world analogy

A "Mac UI kit" and a "Windows UI kit." Each kit ships its own button, checkbox, scrollbar. Use Mac's button with Windows' checkbox and the result looks broken. Choose the kit once; everything matches.

## Problem

```cpp
// Suppose you support multiple themes.
class WinButton    { /* draws Windows-style */ };
class MacButton    { /* draws Mac-style */ };
class WinCheckbox  { /* ... */ };
class MacCheckbox  { /* ... */ };

// Caller picks one kit's worth at a time:
void renderForm(const std::string& theme) {
    if (theme == "win") {
        WinButton   b; WinCheckbox c;
        // ...
    } else if (theme == "mac") {
        MacButton   b; MacCheckbox c;
        // ...
    }
    // every form duplicates this if-cascade
}
```

The choice is duplicated across forms. Adding "Linux" theme means editing every form. Mixing risk: someone uses `WinButton` with `MacCheckbox`.

## Solution

```cpp
class IButton    { public: virtual ~IButton() = default;    virtual void render() = 0; };
class ICheckbox  { public: virtual ~ICheckbox() = default;  virtual void render() = 0; };

class IUIKitFactory {
public:
    virtual ~IUIKitFactory() = default;
    virtual std::unique_ptr<IButton>   createButton()   = 0;
    virtual std::unique_ptr<ICheckbox> createCheckbox() = 0;
};

class WinKitFactory : public IUIKitFactory {
public:
    std::unique_ptr<IButton>   createButton()   override { return std::make_unique<WinButton>(); }
    std::unique_ptr<ICheckbox> createCheckbox() override { return std::make_unique<WinCheckbox>(); }
};

class MacKitFactory : public IUIKitFactory {
public:
    std::unique_ptr<IButton>   createButton()   override { return std::make_unique<MacButton>(); }
    std::unique_ptr<ICheckbox> createCheckbox() override { return std::make_unique<MacCheckbox>(); }
};

// Caller takes the factory and stops thinking about themes.
void renderForm(IUIKitFactory& kit) {
    auto b = kit.createButton();
    auto c = kit.createCheckbox();
    b->render(); c->render();
}
```

The "which kit" decision is made once, at startup. Forms can no longer mix products.

## Class diagram

```mermaid
classDiagram
    class IUIKitFactory {
        <<interface>>
        +createButton()
        +createCheckbox()
    }
    class IButton    { <<interface>> }
    class ICheckbox  { <<interface>> }

    class WinKitFactory
    class MacKitFactory
    class WinButton
    class MacButton
    class WinCheckbox
    class MacCheckbox

    IUIKitFactory <|.. WinKitFactory
    IUIKitFactory <|.. MacKitFactory
    IButton    <|.. WinButton
    IButton    <|.. MacButton
    ICheckbox  <|.. WinCheckbox
    ICheckbox  <|.. MacCheckbox
    WinKitFactory ..> WinButton
    WinKitFactory ..> WinCheckbox
    MacKitFactory ..> MacButton
    MacKitFactory ..> MacCheckbox
```

## When to use Abstract Factory

- You have multiple **families** of related products that must be used together
- You want to enforce that products from one family aren't mixed with another
- You expect new families later (cross-platform UI, multi-DB drivers)

## When NOT to use Abstract Factory

- Only one product to vary — Factory Method is enough
- Families are completely orthogonal — separate factories are simpler

## Pros and cons

Pros:

- Enforces consistency within a family
- Adding a family is one new factory + one new set of products (OCP)
- Caller depends only on interfaces (DIP)

Cons:

- Many classes
- Adding a *new product type* (e.g., "Slider") to all families means editing every factory
- Heavy for two products that don't need to match

## Pattern collisions

- **vs Factory Method** — Factory Method creates *one* product. Abstract Factory creates a *family*.
- **vs Builder** — Builder constructs one complex object step by step. Abstract Factory constructs many simple objects in one call.
- **vs Prototype** — Abstract Factory builds; Prototype clones from existing.

## Common interview follow-ups

- **"How do you add a new product type to all families?"** → Edit the factory interface and every factory implementation. This is the well-known weakness of Abstract Factory.
- **"How does the caller pick the factory?"** → Read a config / env var at startup; instantiate the chosen factory once; inject everywhere.

## Code

See [`abstract_factory.cpp`](abstract_factory.cpp).
