// In-memory File System — single-file demo.
//
// Build:  g++ -std=c++17 -O2 -Wall file_system.cpp -o fs && ./fs

#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class Node {
public:
    explicit Node(std::string name) : name_(std::move(name)) {}
    virtual ~Node() = default;
    const std::string& name() const { return name_; }
    virtual std::size_t size() const = 0;
    virtual bool isDir() const = 0;
protected:
    std::string name_;
};

class File : public Node {
    std::string content_;
public:
    File(std::string n, std::string c) : Node(std::move(n)), content_(std::move(c)) {}
    std::size_t size() const override { return content_.size(); }
    bool isDir() const override { return false; }
    const std::string& content() const { return content_; }
    void setContent(std::string c) { content_ = std::move(c); }
};

class Directory : public Node {
    std::map<std::string, std::unique_ptr<Node>> children_;
public:
    explicit Directory(std::string n) : Node(std::move(n)) {}
    bool isDir() const override { return true; }
    std::size_t size() const override {
        std::size_t s = 0;
        for (const auto& [_, c] : children_) s += c->size();
        return s;
    }

    Node* get(const std::string& n) {
        auto it = children_.find(n);
        return it == children_.end() ? nullptr : it->second.get();
    }
    void add(std::unique_ptr<Node> n) { children_[n->name()] = std::move(n); }
    auto& children() { return children_; }
};

static std::vector<std::string> split(const std::string& path, char sep) {
    std::vector<std::string> out;
    std::stringstream ss(path);
    std::string seg;
    while (std::getline(ss, seg, sep)) if (!seg.empty()) out.push_back(seg);
    return out;
}

class FileSystem {
    std::unique_ptr<Directory> root_ = std::make_unique<Directory>("/");

    Directory* navigate(const std::vector<std::string>& parts, bool createMissing) {
        Directory* cur = root_.get();
        for (const auto& p : parts) {
            Node* child = cur->get(p);
            if (!child) {
                if (!createMissing) return nullptr;
                cur->add(std::make_unique<Directory>(p));
                child = cur->get(p);
            }
            if (!child->isDir()) return nullptr;
            cur = static_cast<Directory*>(child);
        }
        return cur;
    }
public:
    void mkdir(const std::string& path) {
        auto parts = split(path, '/');
        if (!navigate(parts, /*create*/ true)) throw std::invalid_argument("mkdir failed: " + path);
    }

    void addFile(const std::string& path, const std::string& content) {
        auto parts = split(path, '/');
        if (parts.empty()) throw std::invalid_argument("empty path");
        std::string fname = parts.back();
        parts.pop_back();
        Directory* dir = navigate(parts, /*create*/ true);
        if (!dir) throw std::invalid_argument("bad path");
        if (auto* existing = dir->get(fname); existing && !existing->isDir())
            static_cast<File*>(existing)->setContent(content);
        else
            dir->add(std::make_unique<File>(fname, content));
    }

    std::vector<std::string> ls(const std::string& path) {
        auto parts = split(path, '/');
        Directory* dir = navigate(parts, false);
        if (!dir) throw std::invalid_argument("not a directory");
        std::vector<std::string> out;
        for (const auto& [n, c] : dir->children()) out.push_back(c->isDir() ? n + "/" : n);
        return out;
    }

    std::string read(const std::string& path) {
        auto parts = split(path, '/');
        if (parts.empty()) throw std::invalid_argument("empty path");
        std::string fname = parts.back();
        parts.pop_back();
        Directory* dir = navigate(parts, false);
        if (!dir) throw std::invalid_argument("not found");
        Node* n = dir->get(fname);
        if (!n || n->isDir()) throw std::invalid_argument("not a file");
        return static_cast<File*>(n)->content();
    }

    void findRecursive(Directory* dir, const std::string& target,
                       std::string prefix, std::vector<std::string>& out) {
        for (auto& [n, c] : dir->children()) {
            std::string p = prefix + "/" + n;
            if (n == target) out.push_back(p);
            if (c->isDir()) findRecursive(static_cast<Directory*>(c.get()), target, p, out);
        }
    }

    std::vector<std::string> find(const std::string& path, const std::string& target) {
        auto parts = split(path, '/');
        Directory* dir = navigate(parts, false);
        if (!dir) return {};
        std::vector<std::string> out;
        std::string prefix = path == "/" ? "" : path;
        findRecursive(dir, target, prefix, out);
        return out;
    }
};

int main() {
    FileSystem fs;
    fs.mkdir("/home/alice");
    fs.mkdir("/home/bob");
    fs.addFile("/home/alice/notes.txt",  "alice's notes");
    fs.addFile("/home/alice/todo.txt",   "todo list");
    fs.addFile("/home/bob/notes.txt",    "bob's notes");

    std::cout << "ls /home:\n";
    for (const auto& e : fs.ls("/home")) std::cout << "  " << e << '\n';

    std::cout << "ls /home/alice:\n";
    for (const auto& e : fs.ls("/home/alice")) std::cout << "  " << e << '\n';

    std::cout << "read /home/alice/notes.txt:\n  '" << fs.read("/home/alice/notes.txt") << "'\n";

    std::cout << "find /home for 'notes.txt':\n";
    for (const auto& p : fs.find("/home", "notes.txt")) std::cout << "  " << p << '\n';
}
