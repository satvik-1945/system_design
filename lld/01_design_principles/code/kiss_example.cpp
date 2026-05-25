// KISS — Keep It Simple, Stupid
//
// Build:  g++ -std=c++17 -O2 -Wall kiss_example.cpp -o kiss && ./kiss
//
// The simple groupBy beats the clever one-liner every time.

#include <iostream>
#include <map>
#include <string>
#include <vector>

template <typename T, typename KeyFn>
auto groupBy(const std::vector<T>& xs, KeyFn keyFn)
    -> std::map<decltype(keyFn(xs[0])), std::vector<T>>
{
    std::map<decltype(keyFn(xs[0])), std::vector<T>> result;
    for (const T& x : xs) result[keyFn(x)].push_back(x);
    return result;
}

int main() {
    std::vector<std::string> words = {
        "apple", "ant", "bee", "banana", "cat", "ball"
    };
    auto byFirstLetter = groupBy(words, [](const std::string& s) { return s[0]; });
    for (const auto& [letter, group] : byFirstLetter) {
        std::cout << letter << ": ";
        for (const auto& w : group) std::cout << w << ' ';
        std::cout << '\n';
    }
}
