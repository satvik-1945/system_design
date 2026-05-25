# Problem 12 — Logging System

> Design a logging library (think log4j, spdlog).

The interviewer is grading: do you cleanly separate **levels**, **sinks** (where the log goes), and **formatters** (how it looks)? Do you support multiple sinks per logger?

---

## Step 1 — Clarify requirements

- "Log levels?" → `DEBUG, INFO, WARN, ERROR, FATAL`. Threshold per logger.
- "Output sinks?" → Console, file, network. Pluggable.
- "Formatting?" → Configurable string format with timestamp, level, message.
- "Concurrency?" → Yes — multiple threads logging concurrently.
- "Performance?" → Out of scope for v1; mention async sinks as a follow-up.

## Step 2 — Entities

- `Level` enum.
- `LogRecord` — timestamp, level, message.
- `Sink` (interface) — `write(record)`. Implementations: `ConsoleSink`, `FileSink`.
- `Formatter` (interface) — `format(record)`. Implementations: `SimpleFormatter`, `JsonFormatter`.
- `Logger` — name, level threshold, list of sinks.
- `LoggerFactory` (Singleton) — manages loggers by name.

## Step 3 — Class diagram

```mermaid
classDiagram
    class Level
    class LogRecord
    class Sink {
        <<interface>>
        +write(record)
    }
    class ConsoleSink
    class FileSink
    class Formatter {
        <<interface>>
        +format(record) string
    }
    class Logger {
        -name, threshold, sinks, formatter
        +log(level, msg)
        +info(msg)
        +error(msg)
    }
    class LoggerFactory {
        +get(name) Logger
    }

    Sink <|.. ConsoleSink
    Sink <|.. FileSink
    Logger o--> Sink
    Logger o--> Formatter
    LoggerFactory --> Logger
```

## Patterns
- **Singleton** — `LoggerFactory`.
- **Strategy** — `Formatter`.
- **Decorator** — could wrap a sink with `BufferedSink` or `AsyncSink`.
- **Chain of Responsibility** — could chain filter handlers.

## Step 7 — Follow-ups
- Async sink (background thread).
- Rotating file sink (size or time).
- Structured logging (key/value).
- Per-logger filtering (regex on logger name).
