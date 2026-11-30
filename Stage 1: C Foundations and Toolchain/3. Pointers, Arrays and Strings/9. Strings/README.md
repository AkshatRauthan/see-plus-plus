<div align="center">
  <h1>C Strings</h1>
  <p>Exploring C strings, character arrays, string manipulation, pointer-based traversal, parsing, memory operations, and safe string handling.</p>
</div>

<br />

## Part Overview

This section explores how strings are represented and manipulated in C. Unlike higher-level languages, C does not provide a dedicated string type. Strings are character arrays terminated by a null character (`'\0'`), and their memory management, capacity, and safety are handled manually.

The exercises cover string initialization, length, traversal, input/output, copying, concatenation, comparison, searching, modification, parsing, arrays of strings, pointers, standard library functions, and common edge cases.

## Learning Objectives

- Understand the relationship between character arrays and C strings.
- Learn how null terminators define the end of a string.
- Differentiate string length, array capacity, and pointer size.
- Traverse and manipulate strings using indices and pointers.
- Perform string input and output safely.
- Copy, concatenate, compare, search, and modify strings.
- Understand arrays of strings and string pointers.
- Parse string data using standard library functions.
- Recognize buffer overflows, out-of-bounds access, and unterminated strings.
- Develop safe and practical string-handling habits.

## Topics Covered

|   # | Topic                                  | Description                                                         |
| --: | -------------------------------------- | ------------------------------------------------------------------- |
|   1 | String Fundamentals                    | Character arrays, null terminators, and string representation       |
|   2 | String Declaration and Initialization  | Initialization methods, literals, mutable arrays, and pointers      |
|   3 | String Length and Capacity             | `strlen()`, `sizeof`, length vs capacity                            |
|   4 | String Traversal                       | Index-based and pointer-based traversal                             |
|   5 | String Input                           | `scanf()`, `fgets()`, bounded input, and newline handling           |
|   6 | String Output                          | `printf()`, `puts()`, `fputs()`, and `putchar()`                    |
|   7 | String Copying                         | Manual copying, `strcpy()`, and `strncpy()`                         |
|   8 | String Concatenation                   | Manual concatenation, `strcat()`, and `strncat()`                   |
|   9 | String Comparison                      | `strcmp()`, character comparison, and pointer vs content comparison |
|  10 | String Searching                       | `strchr()`, `strrchr()`, `strstr()`, and manual searching           |
|  11 | String Modification                    | Character replacement, insertion, deletion, and mutable strings     |
|  12 | String Parsing                         | Substrings, `strtok()`, delimiters, and extracting fields           |
|  13 | String Arrays                          | Two-dimensional character arrays and arrays of string pointers      |
|  14 | String Pointers                        | Pointer traversal, pointer arithmetic, and pointer reassignment     |
|  15 | String Functions                       | String library and memory functions overview                        |
|  16 | String Edge Cases                      | Empty strings, embedded nulls, missing terminators, and boundaries  |
|  17 | String Review and Practical Guidelines | Comprehensive review of string operations and safety                |

## Core Concepts

### String Representation

C strings are stored as character sequences ending with a null terminator.

| Concept         | Description                                   |
| --------------- | --------------------------------------------- |
| Character       | Single character stored in `char`             |
| Character array | Array of characters, not necessarily a string |
| C string        | Character sequence terminated by `'\0'`       |
| Null terminator | Marks the end of a C string                   |
| String length   | Number of characters before the terminator    |
| String capacity | Total space allocated for the array           |

### Length vs Capacity

| Operation         | Measures            | Includes `'\0'`? |
| ----------------- | ------------------- | ---------------- |
| `strlen(str)`     | String length       | No               |
| `sizeof(array)`   | Array size in bytes | Yes, if present  |
| `sizeof(pointer)` | Pointer size        | Not string size  |

### String and Memory Operations

| Function                 | Purpose                                |
| ------------------------ | -------------------------------------- |
| `strlen()`               | Calculate string length                |
| `strcpy()` / `strncpy()` | Copy strings                           |
| `strcat()` / `strncat()` | Concatenate strings                    |
| `strcmp()` / `strncmp()` | Compare strings                        |
| `strchr()` / `strrchr()` | Search for characters                  |
| `strstr()`               | Search for substrings                  |
| `strtok()`               | Tokenize a string                      |
| `memcpy()`               | Copy memory regions                    |
| `memmove()`              | Copy overlapping memory regions safely |
| `memset()`               | Fill memory with a byte                |
| `memcmp()`               | Compare memory regions                 |
| `memchr()`               | Search memory for a byte               |

## String Safety

String operations in C require careful management of memory and boundaries.

- Always ensure sufficient destination capacity.
- Account for the null terminator when allocating space.
- Avoid writing beyond array boundaries.
- Never modify string literals.
- Ensure strings are null-terminated before using string functions.
- Prefer bounded input functions such as `fgets()`.
- Validate input before parsing or processing.
- Be cautious with functions that do not accept destination capacity.
- Remember that `strncpy()` may not null-terminate the destination.
- Understand the difference between string operations and raw memory operations.

## Tools and Technologies

- **Language:** C
- **Compiler:** Clang
- **Standard:** C11
- **Build System:** GNU Make
- **Debugging:** LLDB
- **Diagnostics:** AddressSanitizer (ASan), UndefinedBehaviorSanitizer (UBSan)

## Build System

The included Makefile supports compiling individual exercises, running programs, and building with sanitizers.

### Commands

| Command          | Description                       |
| ---------------- | --------------------------------- |
| `make`           | Build all exercises               |
| `make all`       | Build all exercises               |
| `make build N=1` | Build a specific exercise         |
| `make run N=1`   | Build and run a specific exercise |
| `make san N=1`   | Build and run with ASan and UBSan |
| `make clean`     | Remove generated build files      |

### Examples

```bash
# Build all exercises
make

# Build exercise 5
make build N=5

# Run exercise 5
make run N=5

# Run exercise 16 with sanitizers
make san N=16

# Remove build artifacts
make clean
```

## Key Takeaways

- C strings are character arrays terminated by `'\0'`.
- String length and allocated capacity are different.
- String pointers do not carry capacity information.
- Most string functions trust the programmer to provide valid memory.
- String operations can easily cause buffer overflows and undefined behavior.
- Safe string handling requires understanding memory, boundaries, and ownership.

This section builds the foundation for working with text and memory in C and prepares for more advanced memory manipulation and systems programming topics.
