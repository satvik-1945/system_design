// Builder — Pizza + HttpRequest, fluent style.
//
// Build:  g++ -std=c++17 -O2 -Wall builder.cpp -o builder && ./builder

#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

// ====================================================================
// 1. Pizza — classic build-your-own example
// ====================================================================

class Pizza {
public:
    // intentionally public for printing; in a real code base they'd be
    // private with const accessors and `friend class PizzaBuilder`.
    std::string size;
    std::string crust;
    std::vector<std::string> toppings;
    bool extraCheese = false;

    void describe() const {
        std::cout << size << " " << crust << " pizza";
        if (extraCheese) std::cout << " (extra cheese)";
        std::cout << " — toppings: ";
        for (size_t i = 0; i < toppings.size(); ++i) {
            std::cout << toppings[i] << (i + 1 < toppings.size() ? ", " : "");
        }
        std::cout << '\n';
    }
};

class PizzaBuilder {
    Pizza p_;
public:
    PizzaBuilder& size(std::string s)        { p_.size = std::move(s);     return *this; }
    PizzaBuilder& crust(std::string c)       { p_.crust = std::move(c);    return *this; }
    PizzaBuilder& addTopping(std::string t)  { p_.toppings.push_back(std::move(t)); return *this; }
    PizzaBuilder& extraCheese(bool yes = true){ p_.extraCheese = yes;      return *this; }

    Pizza build() {
        if (p_.size.empty())  throw std::invalid_argument("size required");
        if (p_.crust.empty()) throw std::invalid_argument("crust required");
        return p_;
    }
};

// ====================================================================
// 2. HttpRequest — many optional fields
// ====================================================================

class HttpRequest {
public:
    std::string method = "GET";
    std::string url;
    std::map<std::string, std::string> headers;
    std::string body;
    int  timeoutMs       = 30'000;
    bool followRedirects = true;
    int  maxRedirects    = 5;
    bool verifyTls       = true;

    void describe() const {
        std::cout << method << " " << url
                  << " (timeout=" << timeoutMs << "ms"
                  << ", followRedirects=" << std::boolalpha << followRedirects
                  << ", verifyTls=" << verifyTls
                  << ")\n";
        for (const auto& [k, v] : headers) {
            std::cout << "  " << k << ": " << v << '\n';
        }
        if (!body.empty()) std::cout << "  body: " << body << '\n';
    }
};

class HttpRequestBuilder {
    HttpRequest r_;
public:
    HttpRequestBuilder& method(std::string m)            { r_.method = std::move(m);   return *this; }
    HttpRequestBuilder& url(std::string u)               { r_.url    = std::move(u);   return *this; }
    HttpRequestBuilder& header(std::string k, std::string v) { r_.headers.emplace(std::move(k), std::move(v)); return *this; }
    HttpRequestBuilder& body(std::string b)              { r_.body   = std::move(b);   return *this; }
    HttpRequestBuilder& timeoutMs(int t)                 { r_.timeoutMs = t;           return *this; }
    HttpRequestBuilder& followRedirects(bool yes)        { r_.followRedirects = yes;   return *this; }
    HttpRequestBuilder& maxRedirects(int n)              { r_.maxRedirects = n;        return *this; }
    HttpRequestBuilder& verifyTls(bool yes)              { r_.verifyTls = yes;         return *this; }

    HttpRequest build() {
        if (r_.url.empty()) throw std::invalid_argument("url required");
        return r_;
    }
};

int main() {
    Pizza p = PizzaBuilder()
                .size("Large")
                .crust("Thin")
                .addTopping("mushroom")
                .addTopping("olives")
                .addTopping("paneer")
                .extraCheese()
                .build();
    p.describe();

    HttpRequest r = HttpRequestBuilder()
                      .method("POST")
                      .url("https://api.example.com/orders")
                      .header("Authorization", "Bearer xyz")
                      .header("Content-Type",  "application/json")
                      .body(R"({"item":"book","qty":1})")
                      .timeoutMs(5000)
                      .build();
    r.describe();

    // Validation example: forgetting `url` fails clearly.
    try {
        HttpRequestBuilder().method("GET").build();
    } catch (const std::exception& e) {
        std::cout << "expected error: " << e.what() << '\n';
    }
}
