# Facade — practice problems

## Problem 1 — Home theater
A `HomeTheaterFacade::watchMovie(title)` orchestrates: lights dim, projector on, screen down, amp on, DVD on, play title. And `endMovie()` reverses it.

## Problem 2 — Bank account opening
Open-account facade orchestrates: identity verification, KYC document upload, credit check, account creation, debit-card request. What's the unhappy-path strategy?

## Problem 3 — CI pipeline
A `CIFacade::run(commitId)` triggers build, test, code-coverage report, deploy-to-staging. Add hooks for fail-fast.

## Problem 4 — Multiple facades
Take problem 2 and split into three facades: `IdentityFacade`, `KycFacade`, `OnboardingFacade`. Discuss when to consolidate vs split.

## Problem 5 — Facade vs Service
A teammate says "facade is just a service object." When are they the same and when are they different? Defend a position.

---

## Common interview follow-ups

| Question                                                       | Answer                                                                                     |
| -------------------------------------------------------------- | ------------------------------------------------------------------------------------------ |
| "What if the facade gets too big?"                             | Split by use case. One facade per workflow / actor.                                          |
| "Should the facade be the only way to use the subsystem?"      | Usually no — power users should still be able to compose subsystem objects directly.         |
| "Where should error handling go?"                              | Facade methods should return clear typed results (`Result<T, Error>`-style). Subsystems can throw. |
| "Facade vs service object?"                                    | Largely the same. Facade emphasizes hiding; service emphasizes capability. Pick one and stay consistent. |
| "How does this hurt testability?"                              | A god facade is hard to mock. A focused facade is fine — inject its subsystems via constructor. |
