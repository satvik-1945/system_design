// SRP — Single Responsibility Principle
//
// Build:  g++ -std=c++17 -O2 -Wall srp_example.cpp -o srp && ./srp
//
// We refactor a god class `Invoice` that does calculation, persistence,
// formatting, and email — into four classes that each have one reason to
// change.

#include <iostream>
#include <string>
#include <vector>

// ---------- The domain object: pure data + calculation ----------
struct LineItem {
    std::string name;
    double      unitPrice;
    int         quantity;
};

class Invoice {
    int                     id_;
    std::vector<LineItem>   items_;
    std::string             customerEmail_;

public:
    Invoice(int id, std::string customerEmail)
        : id_(id), customerEmail_(std::move(customerEmail)) {}

    void addItem(const LineItem& item) { items_.push_back(item); }

    int                          id()            const { return id_; }
    const std::string&           customerEmail() const { return customerEmail_; }
    const std::vector<LineItem>& items()         const { return items_; }

    double calculateTotal() const {
        double total = 0.0;
        for (const auto& it : items_) total += it.unitPrice * it.quantity;
        return total;
    }
};

// ---------- Persistence: owned by the DB team ----------
class InvoiceRepository {
public:
    void save(const Invoice& inv) {
        // pretend we wrote to a database
        std::cout << "[DB] saved invoice id=" << inv.id() << '\n';
    }
};

// ---------- Formatting: owned by the formatting team ----------
class InvoicePrinter {
public:
    std::string format(const Invoice& inv) const {
        std::string out = "Invoice #" + std::to_string(inv.id()) + "\n";
        for (const auto& it : inv.items()) {
            out += "  - " + it.name + " x" + std::to_string(it.quantity)
                +  " @ " + std::to_string(it.unitPrice) + "\n";
        }
        out += "Total: " + std::to_string(inv.calculateTotal()) + "\n";
        return out;
    }
};

// ---------- Notification: owned by the comms team ----------
class InvoiceNotifier {
public:
    void emailToCustomer(const Invoice& inv, const std::string& body) const {
        std::cout << "[Email -> " << inv.customerEmail() << "]\n" << body;
    }
};

int main() {
    Invoice inv(1001, "alex@example.com");
    inv.addItem({"Notebook",  4.50, 3});
    inv.addItem({"Pen",       1.20, 5});

    InvoicePrinter   printer;
    InvoiceRepository repo;
    InvoiceNotifier  notifier;

    std::string formatted = printer.format(inv);
    repo.save(inv);
    notifier.emailToCustomer(inv, formatted);

    return 0;
}
