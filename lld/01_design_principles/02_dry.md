# DRY — Don't Repeat Yourself

> "Every piece of knowledge must have a single, unambiguous, authoritative representation within a system." — Andy Hunt & Dave Thomas, *The Pragmatic Programmer*

DRY is the most over-applied principle in software. Used carefully it's a superpower. Used reflexively it produces unmaintainable abstractions that everyone hates.

## The principle (the careful version)

DRY is about **knowledge**, not **code**. Two snippets that look identical can represent two *different* pieces of knowledge that just happen to be the same today. Merging them couples them forever.

The right question is not "are these two blocks of code the same?" — it's **"will these two blocks of code change together for the same reason?"**

- If yes → factor them. That's DRY.
- If no → leave them alone. Forced DRY couples them and creates a worse mess than the duplication did.

## A clean DRY win

### Bad: tax calculated four different ways

```cpp
double regularPrice(double price)  { return price + price * 0.18; }
double premiumPrice(double price)  { return price + price * 0.18; }
double vipPrice(double price)      { return price + price * 0.18; }
double bulkPrice(double price)     { return price + price * 0.18; }
```

The tax rate (18%) lives in four places. The day GST changes to 12%, you'll find three of the four sites. The fourth produces a customer complaint.

### Good: one home for the rule

```cpp
constexpr double GST_RATE = 0.18;

double withTax(double price) { return price + price * GST_RATE; }

double regularPrice(double p) { return withTax(p); }
double premiumPrice(double p) { return withTax(p); }
double vipPrice(double p)     { return withTax(p); }
double bulkPrice(double p)    { return withTax(p); }
```

One reason to change, one place to change. See [`code/dry_example.cpp`](code/dry_example.cpp).

## A *bad* DRY (the trap)

### "Looks the same, will diverge"

```cpp
struct Customer {
    std::string firstName;
    std::string lastName;
    std::string email;
};

struct Employee {
    std::string firstName;
    std::string lastName;
    std::string email;
};
```

Tempting to extract a `Person` base class. **Don't, yet.** A customer email is for marketing. An employee email is for SSO and badge access. They will diverge: customer gets `marketingOptIn`, employee gets `corporateDomain`. If you've already merged them, you'll start adding fields neither role wants. The duplication was harmless. The premature abstraction is not.

The fix only happens *when divergence becomes painful enough*, not before.

## Where DRY belongs

- **Constants** — magic numbers, regex patterns, error codes
- **Domain rules** — "tax is 18%", "an order needs at least one line item"
- **Algorithms with one canonical form** — sorting, hashing, validation
- **Schema** — DB columns, API DTOs, serialization formats

## Where DRY backfires

- **Two domains that happen to share a shape today**
- **Tests** — test code is allowed to repeat. Forcing a 14-helper-function test base class is worse than a few extra lines.
- **Boilerplate that the language requires** — getter/setter, equality. Generate it; don't abstract it.

## DRY vs WET

The deliberate counter-acronym is **WET — Write Everything Twice**. The idea: until you've written something three times you don't know what the right abstraction is. Coined as the **rule of three**:

> "Two occurrences of similar code are not enough to refactor. Wait for a third."

This is *not* permission to ignore DRY. It is permission to delay it until you have enough information to factor cleanly.

## DRY's hidden corollaries

DRY isn't only about *code* duplication. The principle applies to:

- **Process duplication** — two release pipelines doing the same job
- **Knowledge duplication** — the build steps in `README` and the build steps in CI's YAML
- **Schema duplication** — DB schema and ORM model and API DTO each defining the same fields

In LLD interviews, applying DRY to **schemas** comes up: "How would you avoid duplicating the same fields across `Customer`, `CustomerDTO`, and `CustomerEntity`?" — the answer is mappers and a single source of truth.

## DRY and design patterns

Several patterns are essentially DRY recipes:

- **Template Method** — DRY for algorithm skeletons. The skeleton lives once; subclasses fill in the steps.
- **Strategy** — DRY for context code that needs to vary one step.
- **Decorator** — DRY for cross-cutting concerns (logging, caching) that would otherwise be sprinkled.

## A DRY checklist for code review

Before you extract a helper:

1. Have I seen this duplication at least 3 times? (rule of three)
2. Will all callers change together for the same reason?
3. Will the abstraction's name still make sense if requirements shift in 6 months?
4. Will I reduce or *increase* the cognitive load on readers?

If any answer is "no" or "not sure," leave the duplication.

---

## Interview-grade soundbites

- **"I'll keep these two functions duplicated for now — they look the same but represent different domain rules. I'll factor when divergence becomes obvious."**
- **"This is a textbook DRY violation: the discount logic appears in three classes. I'll lift it into a `Discount` strategy."**
- **"I'm choosing the rule of three here — I want to see one more use case before I extract."**

Continue to [YAGNI →](03_yagni.md)
