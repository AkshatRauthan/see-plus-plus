 <div align="center">
  <h1>Function Pointers and Callbacks</h1>
  Exploring function pointers, callback mechanisms, dispatch tables, generic interfaces, and event-driven programming in C.
</div>

<br />

## Part Overview

This module explores how function pointers enable runtime function selection, callback-based interfaces, and extensible program architectures in C.

It progresses from basic function pointer declarations to a callback-based calculator project.

## Learning Objectives

- Understand function pointer declarations and syntax.
- Pass function pointers as arguments and return them from functions.
- Build arrays and structures containing function pointers.
- Understand callbacks and context pointers.
- Implement generic callback interfaces using `void *`.
- Build event-driven systems and callback managers.
- Identify function pointer safety issues and undefined behavior.

## Topics Covered

|   # | Topic                                          | Description                               |
| --: | ---------------------------------------------- | ----------------------------------------- |
|   1 | Function Pointer Fundamentals                  | Function addresses and invocation         |
|   2 | Function Pointer Declarations                  | Syntax, declarations, and typedef         |
|   3 | Function Pointers as Arguments                 | Passing functions to other functions      |
|   4 | Function Pointers as Return Values             | Returning function pointers               |
|   5 | Arrays of Function Pointers                    | Indexed function dispatch                 |
|   6 | Callback Functions                             | Callback fundamentals                     |
|   7 | Callbacks with `qsort`                         | Custom sorting callbacks                  |
|   8 | Callbacks with `bsearch`                       | Custom search callbacks                   |
|   9 | Function Pointer Tables                        | Operation and command dispatch            |
|  10 | Function Pointers and Structures               | Function pointers inside structures       |
|  11 | Function Pointers and State                    | Context pointers and independent state    |
|  12 | Generic Callbacks with `void` Pointers         | Reusable generic callback interfaces      |
|  13 | Event Handling with Callbacks                  | Event-driven programming                  |
|  14 | Callback Registration and Execution            | Callback management                       |
|  15 | Function Pointer Safety and Undefined Behavior | Invalid calls and incompatible signatures |
|  16 | Callback-Based Calculator                      | Practical callback-based project          |
|  17 | Practical Guidelines                           | Review and design recommendations         |

## Tools and Technologies

- **Language:** C11
- **Compiler:** Clang
- **Debugger:** LLDB
- **Build System:** GNU Make
- **Diagnostics:** AddressSanitizer and UndefinedBehaviorSanitizer

## Build System

The Makefile supports filenames containing spaces and builds each source file independently into `build/`.

### Build all exercises

```bash
make
```

### Build and run a specific exercise

```bash
make run FILE="1. Function Pointer Fundamentals.c"
```

### Build with sanitizers and run

```bash
make san FILE="10. Function Pointers and Structures.c"
```

### Run all compiled exercises

```bash
make test
```

### Clean generated files

```bash
make clean
```

## Key Takeaways

- Function pointers enable runtime function selection.
- Callbacks separate reusable logic from application-specific behavior.
- Context pointers allow callbacks to maintain independent state.
- Function pointer tables provide flexible dispatch mechanisms.
- Event-driven architectures can be implemented using callbacks.
- Compatible function signatures and correct pointer lifetimes are essential for safety.
