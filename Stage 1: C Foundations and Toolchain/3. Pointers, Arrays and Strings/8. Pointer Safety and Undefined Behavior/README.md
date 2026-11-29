<div align="center">
  <h1>Pointer Safety and Undefined Behavior</h1>
  Understanding pointer errors, object lifetimes, memory ownership, undefined behavior, and runtime detection tools in C.
</div>

<br />

## Part Overview

This part explores common pointer safety problems in C and how to prevent them. It covers invalid memory access, dangling pointers, dynamic memory mistakes, pointer arithmetic violations, string buffer safety, and undefined behavior.

It also introduces Clang sanitizers, which help detect memory errors and other undefined operations during program execution.

## Learning Objectives

- Understand pointer validity and object lifetime.
- Identify dangling, null, and uninitialized pointers.
- Recognize invalid pointer arithmetic and out-of-bounds access.
- Understand use-after-free, double-free, invalid-free, and memory leaks.
- Apply safe practices when passing pointers between functions.
- Understand how Clang sanitizers detect programming errors.
- Develop practical guidelines for writing safer C programs.

## Topics Covered

|   # | Source File                                 | Description                                                             |
| --: | ------------------------------------------- | ----------------------------------------------------------------------- |
|   1 | `1. Dangling Pointers.c`                    | Pointers that refer to objects whose lifetime has ended.                |
|   2 | `2. Null Pointer Dereferencing.c`           | Null pointers and the consequences of dereferencing them.               |
|   3 | `3. Uninitialized Pointers.c`               | Indeterminate pointer values and safe initialization.                   |
|   4 | `4. Out of Bounds Pointer Access.c`         | Invalid array access and one-past-the-end pointers.                     |
|   5 | `5. Use After Free.c`                       | Accessing dynamically allocated memory after releasing it.              |
|   6 | `6. Double Free.c`                          | Releasing the same allocation more than once.                           |
|   7 | `7. Invalid Free.c`                         | Passing invalid addresses to `free()`.                                  |
|   8 | `8. Stack Lifetime and Escaping Pointers.c` | Returning or retaining pointers to expired automatic objects.           |
|   9 | `9. Pointer Arithmetic Violations.c`        | Invalid pointer arithmetic and pointer subtraction.                     |
|  10 | `10. Buffer Overflow.c`                     | Reading or writing beyond an object's allocated capacity.               |
|  11 | `11. Reading Uninitialized Memory.c`        | Using objects whose values have not been initialized.                   |
|  12 | `12. Memory Leaks.c`                        | Allocating memory without eventually releasing it.                      |
|  13 | `13. Incorrect Pointer Type Access.c`       | Alignment, effective type, and incompatible pointer access.             |
|  14 | `14. String Buffer Safety.c`                | Null terminators, string capacity, and safe string handling.            |
|  15 | `15. Pointer Safety with Functions.c`       | Pointer validation, lifetime, and ownership across function boundaries. |
|  16 | `16. Sanitizers for Pointer Errors.c`       | Detecting memory errors using Clang sanitizers.                         |
|  17 | `17. Common Pointer Safety Mistakes.c`      | Reviewing common pointer-related programming mistakes.                  |
|  18 | `18. Pointer Safety Practical Guidelines.c` | Applying practical pointer safety rules.                                |

## Important Concepts

### 1. Pointer validity and lifetime

A pointer is safe to dereference only when it refers to a suitable, live object and the access satisfies the language's rules.

| Pointer state         | Meaning                                                                       |
| --------------------- | ----------------------------------------------------------------------------- |
| NULL pointer          | Does not point to an object.                                                  |
| Uninitialized pointer | Contains an indeterminate value.                                              |
| Valid pointer         | Refers to a live object that can legally be accessed.                         |
| Dangling pointer      | Refers to an object whose lifetime has ended.                                 |
| One-past pointer      | Points immediately after an array's final element; it cannot be dereferenced. |

### 2. Dynamic memory management

| Function    | Purpose                                        |
| ----------- | ---------------------------------------------- |
| `malloc()`  | Allocates uninitialized memory.                |
| `calloc()`  | Allocates memory initialized to all-bits-zero. |
| `realloc()` | Resizes an existing allocation.                |
| `free()`    | Releases a dynamically allocated object.       |

Every successful allocation must have a clear ownership and cleanup strategy.

### 3. Undefined behavior

Undefined behavior means the C standard imposes no requirements on what happens.

Examples include:

- Dereferencing a null or dangling pointer.
- Accessing an array outside its bounds.
- Reading an uninitialized object in situations where its value is indeterminate.
- Accessing an object through an incompatible pointer type.
- Performing invalid pointer arithmetic.
- Signed integer overflow.

A program may appear to work, produce unexpected output, corrupt memory, or terminate with a runtime error. A crash is not guaranteed.

### 4. Clang sanitizers

| Sanitizer                            | Main purpose                                                                         |
| ------------------------------------ | ------------------------------------------------------------------------------------ |
| AddressSanitizer (`ASan`)            | Detects many invalid memory accesses, including buffer overflows and use-after-free. |
| UndefinedBehaviorSanitizer (`UBSan`) | Detects supported categories of undefined behavior.                                  |
| MemorySanitizer (`MSan`)             | Detects uses of uninitialized memory.                                                |
| LeakSanitizer (`LSan`)               | Detects memory leaks.                                                                |

Sanitizers detect many errors, but they do not prove that a program is free from undefined behavior.

## Tools and Technologies

- **Language:** C
- **Standard:** C11
- **Compiler:** Clang
- **Warnings:** `-Wall -Wextra -Wpedantic -Wconversion -Wshadow`
- **Debugging:** LLDB
- **Runtime analysis:** AddressSanitizer, UndefinedBehaviorSanitizer, MemorySanitizer, LeakSanitizer

## Build System

The Makefile supports source filenames containing spaces and places generated executables inside `build/`.

### Build all exercises

```bash
make
```

### Build one exercise

```bash
make build N=5
```

### Build and run one exercise

```bash
make run N=5
```

### Build and run with AddressSanitizer and UBSan

```bash
make san N=5
```

### Run MemorySanitizer

```bash
make msan N=16
```

MemorySanitizer requires a compatible runtime environment.

### Clean generated files

```bash
make clean
```

### Compile manually

```bash
clang -std=c11 \
-Wall -Wextra -Wpedantic -Wconversion -Wshadow \
-g -O0 -fno-omit-frame-pointer \
-fsanitize=address,undefined \
-fno-sanitize-recover=undefined \
"5. Use After Free.c" \
-o build/use-after-free
```

## Important Notes

- Dangerous operations are commented out in the exercises so the programs can run safely by default.
- Uncomment one unsafe operation at a time when studying its behavior.
- Compiler warnings are not guaranteed for every instance of undefined behavior.
- Runtime behavior without sanitizers is not predictable for undefined operations.
- Sanitizer reports identify many errors and their source locations, making them useful alongside LLDB.

## Key Takeaways

1. A pointer's validity depends on the lifetime and accessibility of its target object.
2. Dynamic memory requires explicit ownership and cleanup.
3. Pointer arithmetic must respect array boundaries.
4. String buffers must have sufficient capacity for their contents and null terminators.
5. Undefined behavior cannot be understood by relying on one observed runtime result.
6. Compiler warnings, sanitizers, and debuggers complement one another when diagnosing pointer errors.
