# YAGNI — You Aren't Gonna Need It

> "Always implement things when you actually need them, never when you just foresee that you need them." — Ron Jeffries

YAGNI is the antidote to "what if we someday need to…?" It's the principle that lets you ship.

## The principle

If you don't have a concrete current requirement for a feature, abstraction, configuration knob, or layer — **don't build it**. Future you will know more about what's actually needed than present you, and adding it later is almost always cheaper than maintaining it forever.

## The math

Every speculative feature costs:

1. **Build time** — you write it
2. **Read time** — every future engineer reads it forever
3. **Test time** — you maintain its tests
4. **Bug surface** — code you have can break; code you don't have can't
5. **Decision lock-in** — you commit to a shape that may not match the real future need

Then it has *one possible benefit*: you saved time *if* the speculation comes true.

In practice the speculation comes true less than 30% of the time, and when it does, the speculative shape is rarely the right shape. The expected value of speculative work is negative.

## A YAGNI violation

### Bad: a config-driven payment system before you have a second payment provider

```cpp
class PaymentProvider {
public:
    virtual ~PaymentProvider() = default;
    virtual void pay(double amt) = 0;
};

class StripePayment : public PaymentProvider { /* ... */ };

// "But what if we someday support PayPal, Razorpay, and Adyen?"
class PaymentProviderRegistry {
    std::map<std::string, std::unique_ptr<PaymentProvider>> providers_;
public:
    void registerProvider(const std::string& name, std::unique_ptr<PaymentProvider> p);
    PaymentProvider* get(const std::string& name);
};

class PaymentRouter {
    PaymentProviderRegistry& registry_;
    std::map<std::string, std::string> countryToProvider_;
public:
    void setRouting(const std::string& country, const std::string& providerName);
    void pay(const std::string& country, double amount);
};

class PaymentRouterConfigLoader { /* loads routing rules from YAML */ };
```

You added a registry, router, and config loader for **a system with one provider**. Every change to billing now navigates a maze. Tests need fixtures. Onboarding takes a week.

### Good: ship the simple thing, refactor when the second provider arrives

```cpp
class StripePayment {
public:
    void pay(double amount);
};

class CheckoutService {
    StripePayment stripe_;
public:
    void checkout(double amount) { stripe_.pay(amount); }
};
```

Two classes. Done in 10 minutes. When PayPal arrives in month 9, you do the refactor *with knowledge of what PayPal actually needs*, not a guess.

See [`code/yagni_example.cpp`](code/yagni_example.cpp).

## YAGNI doesn't mean "code badly"

YAGNI is often misused as cover for sloppiness. It is **not** permission to:

- skip error handling
- skip the obvious abstraction (the rule of three)
- ship a mess
- avoid SOLID

YAGNI says **don't add things you don't need**. It does not say *don't think*. The standard for "needed" is: a current, concrete requirement, not a hypothetical.

## YAGNI in the LLD interview

This is where YAGNI becomes a *signaling tool*.

A weak candidate hears "design a parking lot" and adds:

- a plugin system for new sensor types
- a multi-region replication scheme
- a configurable pricing-rule DSL
- a Bluetooth license-plate-recognition module

…in the first 5 minutes. None of those were asked for. The interviewer's mental note: *junior. Throws every pattern at the wall.*

A senior candidate says: *"For the requirements you gave me, here's the simple design. If we later add EV charging, here's the one extension point that would make that easy."*

That single sentence — "here's where I'd extend later if I needed to" — gives you all the credit of the abstraction without paying its cost.

## YAGNI vs OCP — they tension, they don't fight

OCP says "be open for extension." YAGNI says "don't build for imagined extensions."

The reconciliation: build for **extensions you have already seen at least twice**. After the third variation, the cost of the abstraction is justified, and OCP wins. Before that, YAGNI wins.

## A YAGNI checklist before you add a feature, abstraction, or layer

1. Is this needed for a story I'm working on right now?
2. If I delete it, what *current* test fails?
3. If the answer to (2) is "none", why am I writing it?

## What "later" actually costs

The fear behind violating YAGNI is "what if it's harder to add later?" In practice:

- Adding a missing abstraction *later* is a small, well-scoped refactor.
- Removing an unneeded abstraction *later* is socially almost impossible — once it exists, half the team has used it for things you didn't intend, and you can't get rid of it.

Asymmetric: late additions are cheap, late removals are not. So defaulting to "don't add" is the safer bet.

---

## Interview-grade soundbites

- **"For the requirements you gave me, I don't need a strategy here yet — but if you tell me you'll have multiple pricing models, I'd add one."**
- **"YAGNI says I shouldn't build a plugin system for hypothetical future payment providers. I'll keep it concrete and refactor when the second one shows up."**
- **"I'll mention this as a future extension point but not implement it now."**

Continue to [KISS →](04_kiss.md)
