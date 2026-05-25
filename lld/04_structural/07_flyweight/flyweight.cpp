// Flyweight — text glyph cache.
//
// Build:  g++ -std=c++17 -O2 -Wall flyweight.cpp -o flyweight && ./flyweight

#include <iostream>
#include <map>
#include <memory>
#include <string>

class Glyph {
    char        ch_;
    std::string font_;
public:
    Glyph(char c, std::string f) : ch_(c), font_(std::move(f)) {
        std::cout << "  [build] glyph '" << ch_ << "' in " << font_ << '\n';
    }
    void draw(int x, int y) const {
        std::cout << "    " << ch_ << " (" << font_ << ") @ ("
                  << x << ',' << y << ")\n";
    }
};

class GlyphFactory {
    std::map<std::pair<char, std::string>, std::unique_ptr<Glyph>> pool_;
public:
    const Glyph& get(char c, const std::string& font) {
        auto key = std::make_pair(c, font);
        auto it = pool_.find(key);
        if (it == pool_.end()) {
            auto p = std::make_unique<Glyph>(c, font);
            it = pool_.emplace(key, std::move(p)).first;
        }
        return *it->second;
    }
    size_t size() const { return pool_.size(); }
};

int main() {
    GlyphFactory factory;
    std::string text = "abracadabra";
    int x = 0;
    for (char c : text) {
        const Glyph& g = factory.get(c, "Roboto");
        g.draw(x, 0);
        x += 10;
    }
    std::cout << "unique glyphs allocated: " << factory.size()
              << " for " << text.size() << " characters drawn\n";
}
