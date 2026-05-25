# Visitor — practice

1. Add a `RenderSvgVisitor` that emits `<circle>` / `<rect>` strings.
2. Add a `Triangle` element type and observe how every visitor must change.
3. Compare Visitor with `std::variant` + `std::visit` (the modern C++ alternative).
