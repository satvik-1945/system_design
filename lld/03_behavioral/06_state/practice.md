# State — practice problems

## Problem 1 — Order workflow
Model an `Order` with states `Created → Paid → Shipped → Delivered → Cancelled`. Define which transitions are valid; reject the invalid ones.

## Problem 2 — TCP-like socket FSM
States: `Closed → Listen → SynRcvd → Established → CloseWait → Closed`. Events: `passiveOpen, syn, ack, close`. Wire it up and verify the happy path.

## Problem 3 — Document workflow
A document has states `Draft → InReview → Approved → Published`. The `submit()` event from `Draft` goes to `InReview`. From `InReview`, `approve()` -> `Approved`, `reject()` -> `Draft`. Implement.

## Problem 4 — State-owned vs context-owned
Reimplement [`state.cpp`](state.cpp)'s vending machine using a *table-driven* FSM (a `map<{state, event}, state>`). Compare LOC and readability.

## Problem 5 — Logging transitions
Add a `void onEnter()` and `void onExit()` to your `State` interface. Use them to log transitions. What are common uses for these hooks (animations, timers, audit trail)?

---

## Common interview follow-ups

| Question                                                | Answer                                                                          |
| ------------------------------------------------------- | ------------------------------------------------------------------------------- |
| "How is this different from Strategy?"                  | Strategy is *picked by the client*; State *changes itself* based on transitions. |
| "Should states be singletons or instances?"             | Stateless states can be singletons. Stateful or transient states are per-instance. |
| "How do you serialize an FSM?"                          | Persist the state's name (string); reconstruct from name on load.                 |
| "What about hierarchical states?"                       | Use composite states; parent handles common transitions, children specialize.    |
| "How do you handle concurrent events on the same FSM?"  | Either serialize via mutex, or move to actor model (one FSM per actor thread).   |
