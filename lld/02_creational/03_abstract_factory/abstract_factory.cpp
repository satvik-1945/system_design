// Abstract Factory — UI kit (Windows + Mac).
//
// Build:  g++ -std=c++17 -O2 -Wall abstract_factory.cpp -o af && ./af

#include <iostream>
#include <memory>

class IButton   { public: virtual ~IButton()   = default; virtual void render() = 0; };
class ICheckbox { public: virtual ~ICheckbox() = default; virtual void render() = 0; };

class WinButton   : public IButton   { public: void render() override { std::cout << "[Win] button\n"; } };
class MacButton   : public IButton   { public: void render() override { std::cout << "[Mac] button\n"; } };
class WinCheckbox : public ICheckbox { public: void render() override { std::cout << "[Win] checkbox\n"; } };
class MacCheckbox : public ICheckbox { public: void render() override { std::cout << "[Mac] checkbox\n"; } };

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

void renderForm(IUIKitFactory& kit) {
    auto b = kit.createButton();
    auto c = kit.createCheckbox();
    b->render();
    c->render();
}

int main() {
    WinKitFactory win;
    MacKitFactory mac;
    std::cout << "-- Windows form --\n";
    renderForm(win);
    std::cout << "-- Mac form --\n";
    renderForm(mac);
}
