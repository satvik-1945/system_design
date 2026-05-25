// Adapter — payment gateway adapter + media-player adapter.
//
// Build:  g++ -std=c++17 -O2 -Wall adapter.cpp -o adapter && ./adapter

#include <iostream>
#include <map>
#include <memory>
#include <string>

// ====================================================================
// 1. Payment gateway adapter
// ====================================================================
class IPaymentGateway {
public:
    virtual ~IPaymentGateway() = default;
    virtual void charge(double rupees, const std::string& accountId) = 0;
};

// Imagine this is a vendor SDK we can't change.
class StripeApi {
public:
    void makePayment(int cents, const char* token, const char* currency) {
        std::cout << "[Stripe] " << cents << "c " << currency
                  << " -> token " << token << '\n';
    }
};

class StripeAdapter : public IPaymentGateway {
    StripeApi&                          stripe_;
    std::map<std::string, std::string>  tokenByAccount_;
public:
    StripeAdapter(StripeApi& s, std::map<std::string, std::string> t)
        : stripe_(s), tokenByAccount_(std::move(t)) {}

    void charge(double rupees, const std::string& accountId) override {
        int cents = static_cast<int>(rupees * 100);
        stripe_.makePayment(cents, tokenByAccount_.at(accountId).c_str(), "INR");
    }
};

// Another vendor with yet another shape.
class RazorpayApi {
public:
    void capturePayment(const std::string& orderId, double amount) {
        std::cout << "[Razorpay] orderId=" << orderId
                  << " amount=" << amount << '\n';
    }
};

class RazorpayAdapter : public IPaymentGateway {
    RazorpayApi&                       rzp_;
    std::map<std::string, std::string> orderByAccount_;
public:
    RazorpayAdapter(RazorpayApi& r, std::map<std::string, std::string> orders)
        : rzp_(r), orderByAccount_(std::move(orders)) {}

    void charge(double rupees, const std::string& accountId) override {
        rzp_.capturePayment(orderByAccount_.at(accountId), rupees);
    }
};

// Client speaks only the target interface — vendor-neutral.
void checkout(IPaymentGateway& gw, double amt, const std::string& acc) {
    std::cout << "client: charging " << amt << " to " << acc << '\n';
    gw.charge(amt, acc);
}

// ====================================================================
// 2. Media player (the textbook adapter example)
// ====================================================================
class MediaPlayer {
public:
    virtual ~MediaPlayer() = default;
    virtual void play(const std::string& type, const std::string& filename) = 0;
};

class AdvancedMediaPlayer {
public:
    virtual ~AdvancedMediaPlayer() = default;
    virtual void playMp4(const std::string& f) = 0;
    virtual void playVlc(const std::string& f) = 0;
};

class Mp4Player : public AdvancedMediaPlayer {
public:
    void playMp4(const std::string& f) override { std::cout << "  playing mp4: " << f << '\n'; }
    void playVlc(const std::string&) override   {}
};
class VlcPlayer : public AdvancedMediaPlayer {
public:
    void playMp4(const std::string&) override   {}
    void playVlc(const std::string& f) override { std::cout << "  playing vlc: " << f << '\n'; }
};

class MediaAdapter : public MediaPlayer {
    std::unique_ptr<AdvancedMediaPlayer> impl_;
public:
    explicit MediaAdapter(const std::string& type) {
        if (type == "mp4")      impl_ = std::make_unique<Mp4Player>();
        else if (type == "vlc") impl_ = std::make_unique<VlcPlayer>();
    }
    void play(const std::string& type, const std::string& f) override {
        if (type == "mp4")      impl_->playMp4(f);
        else if (type == "vlc") impl_->playVlc(f);
    }
};

class AudioPlayer : public MediaPlayer {
public:
    void play(const std::string& type, const std::string& f) override {
        if (type == "mp3") {
            std::cout << "  playing mp3: " << f << '\n';
        } else if (type == "mp4" || type == "vlc") {
            MediaAdapter(type).play(type, f);
        } else {
            std::cout << "  unsupported: " << type << '\n';
        }
    }
};

int main() {
    std::cout << "-- Payment gateways --\n";
    StripeApi   stripe;
    RazorpayApi rzp;

    StripeAdapter   sg(stripe, {{"acct_42", "tok_abc"}});
    RazorpayAdapter rg(rzp,    {{"acct_42", "ord_xyz"}});

    checkout(sg, 199.50, "acct_42");
    checkout(rg, 199.50, "acct_42");

    std::cout << "\n-- Audio player with adapter --\n";
    AudioPlayer p;
    p.play("mp3", "song.mp3");
    p.play("mp4", "video.mp4");
    p.play("vlc", "movie.vlc");
    p.play("avi", "old.avi");
}
