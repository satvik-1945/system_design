# The LLD Interview Approach Template

> Read this once, slowly. Then re-read it before every mock interview. **This is the script you will follow for every problem in this folder, and in every real interview.**

If you do nothing else from this course, internalize the structure on this page. The patterns and principles are what fill in the boxes; this template is the boxes themselves.

---

## The 7-step approach (60-minute round)

```
0:00–0:06   Step 1 — Clarify requirements
0:06–0:08   Step 2 — Identify actors
0:08–0:13   Step 3 — Identify entities
0:13–0:23   Step 4 — Define relationships + class diagram
0:23–0:28   Step 5 — Apply patterns + principles (out loud)
0:28–0:48   Step 6 — Code the interesting bits
0:48–0:60   Step 7 — Follow-ups, edge cases, scaling
```

---

## Step 1 — Clarify requirements (4–6 min)

The interviewer's prompt is *intentionally* under-specified. Your first move is questions, not code.

### Functional requirements (what does it do?)

- Who are the users? What can they do?
- What inputs and outputs?
- Happy-path use cases (3–5)?
- Edge / error cases?

### Non-functional requirements (how well?)

- Single-threaded or concurrent?
- Number of concurrent users? Latency budget?
- Persistence — in-memory only, or durable across restarts?
- Networked — single process, or distributed?

### Scope

- What is **out of scope**? (Critical — write it on the board.)

### Concrete example — Parking Lot

You'd ask:
- "Multiple floors? Multiple parking lots?"
- "Bike, car, truck — different sizes?"
- "Pricing — flat, hourly, weekend? Free?"
- "Reservations or only walk-ins?"
- "Single-threaded or do we model concurrent entry/exit?"
- "Persistent state, or in-memory?"

Whatever the interviewer says becomes a *written* assumption on the board. **Always write down the answers.** The board is your contract.

---

## Step 2 — Identify actors (2 min)

Who *uses* the system? Externals usually become entry points or facade methods.

For Parking Lot: `Customer`, `ParkingAttendant`, `Admin`, `PaymentProcessor` (external).

Write actors on the board. Each will own at least one path through your system.

---

## Step 3 — Identify entities (5 min)

The **nouns** in your problem statement are the candidate entities. Underline every noun in the prompt + your clarified requirements. Then ruthlessly:

1. **Merge synonyms** — "vehicle" and "car" might be the same; or "car" might be a kind of "vehicle" (inheritance).
2. **Drop attributes** — "registration number" is probably a field on `Vehicle`, not its own class.
3. **Group related concepts** — "ticket", "receipt", "invoice" might collapse into one type if they share a lifecycle.

For Parking Lot: `ParkingLot`, `Floor`, `ParkingSpot`, `Vehicle`, `Ticket`, `Payment`, `EntryGate`, `ExitGate`, `DisplayBoard`.

For each entity, write a one-line responsibility statement. If you can't, the entity is wrong.

---

## Step 4 — Define relationships + class diagram (8–10 min)

For each entity, ask:

- **Owns** what? (composition — solid diamond)
- **References** what? (aggregation — hollow diamond)
- **Inherits from / implements** what? (hollow triangle)
- **Does** what? (responsibilities → methods)

Draw a UML class diagram. You don't need every method; just the **important** ones.

Example for Parking Lot:

```mermaid
classDiagram
    class ParkingLot {
        -floors : List~Floor~
        +parkVehicle(v : Vehicle) Ticket
        +unparkVehicle(t : Ticket) Payment
    }
    class Floor {
        -spots : List~ParkingSpot~
        +findFreeSpot(t : VehicleType) ParkingSpot
    }
    class ParkingSpot {
        <<abstract>>
        -id : int
        -occupied : bool
        +canFit(v : Vehicle) bool
    }
    class Vehicle {
        <<abstract>>
        -plate : str
        -type : VehicleType
    }
    ParkingLot "1" *-- "many" Floor
    Floor "1" *-- "many" ParkingSpot
    ParkingSpot ..> Vehicle : holds
```

This single diagram is worth 30% of your interview score.

---

## Step 5 — Apply patterns + principles (5 min)

This is where senior signal happens. Walk through your design and **name** the patterns/principles you would use, out loud:

- "I'll use **Strategy** for `PricingStrategy` because we have flat / hourly / weekend, and they're swappable."
- "`ParkingLot` will be a **Singleton** for the prompt as stated, since there's only one — but if we needed multiple lots I'd add a `ParkingLotManager` registry instead."
- "`ParkingSpot` will use the **State** pattern with `FreeState` and `OccupiedState` so transitions are explicit."
- "Pricing depending on time-of-day is **OCP-friendly** — adding a holiday strategy is one new class."
- "`DisplayBoard` is an **Observer** of `ParkingLot` — it gets notified when free count changes."

The interviewer is grading on a rubric. "Candidate identified pattern X by name and justified its use" is usually a checkbox. Hand them the checkbox.

---

## Step 6 — Code the interesting bits (15–20 min)

You will not have time to code the whole system. Pick the 2–3 classes that demonstrate the most insight:

- The **interface** of the most polymorphic abstraction (`PricingStrategy`)
- One concrete implementation
- The **state machine** of `ParkingSpot`
- The **main flow** — `parkVehicle()` end-to-end

**Stub** the rest with class signatures only. Write `// ... obvious getters and constructors omitted ...`. The interviewer cares about insight, not boilerplate.

### Coding tips

- Type at a normal pace; talking is more important than typing
- Comments → say "I'd add error handling here" rather than writing it all
- Fail fast — `throw std::invalid_argument` for nonsense input, don't try to handle every edge case
- Use `std::unique_ptr` and `std::shared_ptr` correctly; raw `new` only for legacy reasons
- Prefer interfaces over concrete classes in member declarations (DIP)

---

## Step 7 — Follow-ups, edge cases, scaling (10–12 min)

The interviewer will press you. Have answers ready for these:

| Pressure                                                    | The senior answer                                                                              |
| ----------------------------------------------------------- | ---------------------------------------------------------------------------------------------- |
| "Now make it thread-safe."                                  | Identify shared state. Add `std::mutex`. Mention finer-grained alternatives (per-floor lock).   |
| "Now scale to 1000 lots."                                   | Move from Singleton to a `ParkingLotManager` keyed by ID. Each lot is independent.              |
| "How would you add EV charging?"                            | New `EVSpot` subclass, new `EVPricingStrategy`. Existing classes don't change (OCP).             |
| "What if payment fails?"                                    | Define the rollback: don't release the spot, retry, or move to a `PendingPayment` state.        |
| "How do you handle abandoned cars?"                         | A periodic job scans spots whose `parkedAt` exceeds a threshold; flag, notify, fine.            |
| "What if the database goes down?"                           | Local cache + write-behind queue. Out of LLD scope but worth acknowledging.                     |
| "Is this code unit-testable?"                               | Yes — concrete classes are injected via constructor, so I can swap in mocks.                    |
| "What would you change with hindsight?"                     | One real candidate weakness: pick something. Honest reflection scores well.                     |

---

## Pre-built phrases that score well

Memorize these. Use them naturally.

- *"Before I start designing, can I clarify a few requirements?"*
- *"Let me state my assumptions out loud and write them on the board."*
- *"This is open for extension — to add a new X, I'd write one new class."*
- *"I'd use the Strategy pattern here because…"*
- *"In production I'd inject this via constructor for testability."*
- *"For thread safety, I'd add a mutex around this map."*
- *"This is the simplest design that meets the requirements. We can scale up if needed."*
- *"If we wanted to add Y later, the extension point would be Z."*

---

## Anti-patterns to avoid

- Starting to code in the first 5 minutes
- Adding patterns nobody asked for ("I added Visitor for future-proofing")
- Listing every possible feature instead of just delivering on the prompt
- One-letter variable names
- Ignoring concurrency entirely
- Saying "I would do X" without doing or sketching X — the interviewer wants to see something concrete

---

## How to use this folder

Each problem in this folder follows this template literally. The README walks through Steps 1–7 for that problem, the diagrams are in Mermaid, and the code files are the "Step 6" output. After reading 2–3 problems, the structure becomes second nature.

Now go read [Parking Lot →](01_parking_lot/README.md) — the problem you are most likely to be asked.
