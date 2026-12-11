# String and Memory Library

<div align="center">
  <h1>String and Memory Library</h1>
  Exploring C's standard string and memory functions, including string manipulation, byte-level operations, memory copying, comparison, searching, and safe memory handling.
</div>

## Part Overview

This module explores the `<string.h>` library and the underlying memory operations used to manipulate strings and raw memory.

It covers standard library functions, their manual implementations, buffer management, structure memory layouts, and common sources of undefined behavior.

## Learning Objectives

- Understand the functions provided by `<string.h>`.
- Work with null-terminated strings and raw memory regions.
- Perform string copying, concatenation, comparison, and searching.
- Understand the differences between bounded and unbounded operations.
- Implement common string and memory functions manually.
- Understand overlapping memory regions and structure padding.
- Identify buffer overflows, invalid memory accesses, and other undefined behavior.

## Topics Covered

|   # | Source file                                            | Topics                                                 |
| --: | ------------------------------------------------------ | ------------------------------------------------------ |
|   1 | `1. String.h Library Overview.c`                       | Library overview, function categories, return values   |
|   2 | `2. strlen and String Length.c`                        | String length, null terminators, manual implementation |
|   3 | `3. strcpy and String Copying.c`                       | String copying, destination capacity                   |
|   4 | `4. strncpy and Bounded Copying.c`                     | Bounded copying, padding, truncation                   |
|   5 | `5. strcat and String Concatenation.c`                 | String concatenation, buffer capacity                  |
|   6 | `6. strncat and Bounded Concatenation.c`               | Bounded concatenation, available capacity              |
|   7 | `7. strcmp and String Comparison.c`                    | Lexicographical comparison, return values              |
|   8 | `8. strncmp and Bounded Comparison.c`                  | Bounded string comparison                              |
|   9 | `9. strchr and Character Searching.c`                  | First character occurrence                             |
|  10 | `10. strrchr and Reverse Character Searching.c`        | Last character occurrence                              |
|  11 | `11. strstr and Substring Searching.c`                 | Substring searching                                    |
|  12 | `12. strtok and String Tokenization.c`                 | Tokenization, delimiters, internal state               |
|  13 | `13. memcpy and Memory Copying.c`                      | Byte copying, non-overlapping regions                  |
|  14 | `14. memmove and Overlapping Memory.c`                 | Overlapping memory, copy direction                     |
|  15 | `15. memset and Memory Initialization.c`               | Byte filling, memory initialization                    |
|  16 | `16. memcmp and Memory Comparison.c`                   | Raw memory comparison                                  |
|  17 | `17. memchr and Memory Searching.c`                    | Raw memory searching                                   |
|  18 | `18. Memory Operations with Structures.c`              | Structure copying, padding, shallow copies             |
|  19 | `19. Implementing Standard Memory Functions.c`         | Manual implementations of memory functions             |
|  20 | `20. String and Memory Library Practical Guidelines.c` | Review, safety, practical guidelines                   |

## Important Concepts

### Strings vs. Raw Memory

| Feature     | String operations                   | Memory operations             |
| ----------- | ----------------------------------- | ----------------------------- |
| Data        | Null-terminated character sequences | Arbitrary bytes               |
| Length      | Usually determined by `'\0'`        | Explicit byte count           |
| Examples    | `strlen`, `strcpy`, `strcmp`        | `memcpy`, `memmove`, `memcmp` |
| Binary data | Not generally suitable              | Supported                     |

### Copying Memory

| Function    | Overlapping regions | Purpose                             |
| ----------- | ------------------- | ----------------------------------- |
| `memcpy()`  | Not supported       | Copy bytes                          |
| `memmove()` | Supported           | Safely copy bytes                   |
| `strcpy()`  | Not supported       | Copy a null-terminated string       |
| `strncpy()` | Not supported       | Copy a bounded number of characters |

### Common Safety Rules

- Always account for the null terminator when allocating string buffers.
- Verify destination capacity before copying or concatenating strings.
- Do not assume `strncpy()` always null-terminates its destination.
- Use `memmove()` when memory regions may overlap.
- Pass accurate byte counts to memory functions.
- Do not use `memcmp()` as a general structure equality check because of padding.
- Remember that copying a structure containing pointers produces a shallow copy.
- Use sanitizers to detect out-of-bounds memory accesses and other memory errors.

## Tools and Technologies

- **Language:** C11
- **Compiler:** Clang
- **Debugger:** LLDB
- **Build System:** GNU Make
- **Libraries:** `<string.h>`, `<stdio.h>`, `<stddef.h>`, `<stdbool.h>`, `<stdint.h>`
- **Diagnostics:** AddressSanitizer and UndefinedBehaviorSanitizer

## Build System

The Makefile automatically discovers numbered `.c` files in the current directory and handles filenames containing spaces.

### Build all exercises

```bash
make
```

### Run a specific exercise

```bash
make run FILE="1. String.h Library Overview.c"
```

### Build and run with sanitizers

```bash
make san FILE="19.
```
