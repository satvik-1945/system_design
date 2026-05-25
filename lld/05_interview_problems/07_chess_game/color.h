#pragma once

enum class Color { White, Black };

inline Color other(Color c) { return c == Color::White ? Color::Black : Color::White; }
inline const char* colorName(Color c) { return c == Color::White ? "White" : "Black"; }
