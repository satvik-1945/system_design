# Problem 11 — In-Memory File System

> Design an in-memory file system supporting `mkdir`, `addFile`, `ls`, `readFile`, `find`.

A textbook **Composite** problem. The interviewer is grading: do you treat files and directories uniformly through a base type? Do you traverse cleanly?

---

## Step 1 — Clarify requirements

- "Directory has files and sub-directories." → Yes (Composite).
- "Path separator?" → "/".
- "Operations?" → `mkdir`, `addFile(path, content)`, `ls(path)`, `read(path)`, `find(rootPath, name)`.
- "Permissions?" → Out of scope.

## Step 2 — Entities

- `Node` (abstract) — `name()`, `type()`, `size()`.
- `File` — content.
- `Directory` — children map name -> Node.
- `FileSystem` — facade with path navigation.

## Step 3 — Class diagram

```mermaid
classDiagram
    class Node {
        <<abstract>>
        +name() string
        +size() int
    }
    class File {
        -content : string
    }
    class Directory {
        -children : map~name, Node~
    }
    class FileSystem {
        -root : Directory
        +mkdir(path)
        +addFile(path, content)
        +ls(path) string[]
        +read(path) string
        +find(path, name) string[]
    }
    Node <|-- File
    Node <|-- Directory
    Directory o-- Node
    FileSystem *-- Directory
```

## Pattern
- **Composite** is the spine.

## Step 7 — Follow-ups
- Symbolic links — a special `LinkNode` resolving to another path.
- Permissions — owner / group / world; `read/write/execute`.
- Concurrent read-write safety (RW-locks).
