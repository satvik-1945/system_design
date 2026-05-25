# Observer — practice problems

## Problem 1 — Weather station
A `WeatherStation` publishes (temperature, humidity, pressure). Build observers for `CurrentDisplay`, `StatisticsDisplay` (running mean), and `ForecastDisplay`. Verify a new observer can be added without touching the station.

## Problem 2 — Parking lot display board
A `ParkingLot` has a `DisplayBoard` showing free spots per floor. Use Observer so the board updates when any vehicle enters or exits.

## Problem 3 — Auction bidding
An `Auction` notifies bidders of new highest bids. When a bidder withdraws, they unsubscribe. What's the right data type for the observer collection if bidders frequently join/leave?

## Problem 4 — Filtered observers
A `LogStream` has many subscribers, each interested in a different log level. Add an optional filter so an observer only receives events matching a predicate.

## Problem 5 — Thread-safe Observer
Make [`observer.cpp`](observer.cpp) safe under concurrent `setPrice` and `subscribe`. Discuss: lock during `notify`? Copy the list under the lock and notify outside? What's the trade-off?

---

## Common interview follow-ups

| Question                                                    | Answer                                                                          |
| ----------------------------------------------------------- | ------------------------------------------------------------------------------- |
| "What if an observer is destroyed before it unsubscribes?"  | Use `weak_ptr` or require explicit `unsubscribe` in destructor.                   |
| "How do you avoid recursive notification loops?"            | Detect re-entry, queue events, or design states so they can't trigger each other. |
| "What's the order of notification?"                         | Insertion order by default; document it. Sort the list if priorities matter.     |
| "Sync or async?"                                            | Sync = simpler. Async = decouples slow observers but adds complexity.            |
| "How does this differ from Pub/Sub?"                        | Pub/Sub adds a broker; Observer is direct subject-observer.                       |
