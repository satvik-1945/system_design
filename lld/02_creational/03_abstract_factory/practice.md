# Abstract Factory — practice problems

## Problem 1 — Database driver kit
Build `IDbDriverFactory` producing `IConnection`, `ICommand`, `IResultSet` for MySQL and Postgres families. Verify that mixing across families is impossible.

## Problem 2 — Theme kit
Build `IThemeFactory` producing `IBackground`, `IFont`, `IIcon`. Concrete: `LightTheme`, `DarkTheme`. Switch at runtime.

## Problem 3 — Pizza store regional families
A `PizzaStoreFactory` with `NYStyle` and `ChicagoStyle` factories that produce different `Dough`, `Sauce`, `Cheese`. Construct two pizzas via the same caller.

## Problem 4 — Adding a new product
You add `IDropdown` to the UI kit. What edits are needed across the factories? What's the design alternative if this happens often?

---

## Common interview follow-ups

| Question                                                | Answer                                                                                  |
| ------------------------------------------------------- | --------------------------------------------------------------------------------------- |
| "Abstract Factory vs Factory Method?"                   | Factory Method = one product. Abstract Factory = family.                                  |
| "Adding a new product hurts — can we avoid this?"       | Use a registry / DI container, or move to "feature kits" with composable parts.           |
| "How is the chosen factory injected?"                   | One global startup-time decision; inject the chosen `IUIKitFactory` everywhere.           |
