# Strategy — practice problems

## Problem 1 — Sort strategies
Implement `bubbleSort`, `mergeSort`, `quickSort` as strategies behind a common `SortStrategy` interface. Add a `Sorter` context that uses the chosen strategy.

## Problem 2 — Compression strategies
Implement `ZipStrategy`, `GzipStrategy`, `Bzip2Strategy` (mock the actual compression — just print). Wire to a `FileExporter` that picks compression by file extension.

## Problem 3 — Discount stack
Take the `OcpExample` discount strategies and add a `StackedDiscount` that *contains* a `vector<DiscountStrategy*>` and applies all of them in sequence. Why is this Composite + Strategy, not just Strategy?

## Problem 4 — Pricing from config
Read pricing rules from a config map: `{"weekday": "hourly", "weekend": "weekend", "holiday": "tiered"}`. The right strategy is selected by date.

## Problem 5 — `std::function` vs class hierarchy
Reimplement [`strategy.cpp`](strategy.cpp) using only `std::function<double(double, int)>`. Compare readability, testability, error messages, and code size.

---

## Common interview follow-ups

| Question                                          | Answer                                                                                  |
| ------------------------------------------------- | --------------------------------------------------------------------------------------- |
| "How is this different from State?"               | Strategy is *chosen by the client*; State is *managed by the object* and changes itself. |
| "Why not use `std::function`?"                    | Fine for one-method strategies. For multi-method or stateful strategies, use class.       |
| "How do you avoid an `if`-cascade choosing strategy?" | Combine with a Factory or a registered factory map.                                       |
| "What if strategies share state?"                 | They probably aren't really separate strategies. Or share via a context object.           |
| "How do you test the context independently of strategies?" | Mock the `Strategy` interface, inject the mock, assert the context calls it.              |
