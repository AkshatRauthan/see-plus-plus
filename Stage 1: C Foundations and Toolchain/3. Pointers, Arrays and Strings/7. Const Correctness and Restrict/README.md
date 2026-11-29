 <div align="center">
  <h1>Const Correctness and Restrict</h1>
  Exploring const-qualified pointers, read-only data, pointer qualification, API design, and the restrict keyword for controlling pointer-based memory access and enabling compiler optimizations.
</div>

<br />

## Part Overview

This part explores two important C features: `const` and `restrict`.

It begins with understanding how `const` applies to pointers and the data they reference, then moves into function parameters, multilevel pointers, structures, arrays, and API design.

The second half introduces `restrict`, examining its role in pointer aliasing, array processing, memory access contracts, and compiler optimization.

## Learning Objectives

- Understand the different forms of const-qualified pointers.
- Distinguish between constant data and constant pointers.
- Apply `const` correctly to function parameters and return types.
- Understand const qualification with multilevel pointers and arrays.
- Use `const` and `volatile` together.
- Understand the purpose and rules of `restrict`.
- Recognize pointer aliasing and restricted-access contracts.
- Identify situations where `restrict` can help compiler optimization.
- Design safer and clearer function APIs.

## Topics Covered

### 1. Const Correctness

|   # | File                                  | Description                                        |
| --: | ------------------------------------- | -------------------------------------------------- |
|   1 | Pointer to Constant Data              | Prevent modifying data through a pointer           |
|   2 | Constant Pointer to Data              | Prevent pointer reassignment                       |
|   3 | Constant Pointer to Constant Data     | Combine both restrictions                          |
|   4 | Const Pointers in Function Parameters | Read-only pointer parameters                       |
|   5 | Const with Multilevel Pointers        | Qualification across pointer levels                |
|   6 | Const with Structures                 | Read-only structure members through pointers       |
|   7 | Const with Arrays                     | Const-qualified arrays and array parameters        |
|   8 | Const Return Values                   | Const-qualified function return types              |
|   9 | Const with Global and Static Data     | File-scope and static const objects                |
|  10 | Const and Pointer Compatibility       | Qualification conversions and compatibility        |
|  11 | Const with Pointer Arrays             | Arrays containing const-qualified pointers or data |
|  12 | Const in API Design                   | Designing read-only interfaces                     |
|  13 | Const and Multidimensional Arrays     | Const qualification with array dimensions          |
|  14 | Const and Volatile                    | Combining two type qualifiers                      |

### 2. Restrict

|   # | File                                        | Description                                       |
| --: | ------------------------------------------- | ------------------------------------------------- |
|  15 | Restrict Pointer Fundamentals               | Introduction to restricted pointers               |
|  16 | Restrict and Pointer Aliasing               | Pointer aliasing and restricted-access rules      |
|  17 | Restrict with Arrays                        | Restricted pointers in array-processing functions |
|  18 | Restrict in Function APIs                   | Using restrict in function interfaces             |
|  19 | Restrict and Performance                    | Compiler optimization and performance             |
|  20 | Restrict, Memcpy and Overlapping Buffers    | Understanding overlap and memory-copy operations  |
|  21 | Restrict Review and Practical Guidelines    | Review of restrict rules and usage                |

## Key Concepts

### 1. Const Pointer Variations

The position of `const` determines whether the pointer, the pointed-to data, or both are restricted.

| Declaration            | Pointed Data                  | Pointer         |
| ---------------------- | ----------------------------- | --------------- |
| `const int *ptr`       | Cannot modify through pointer | Can reassign    |
| `int *const ptr`       | Can modify                    | Cannot reassign |
| `const int *const ptr` | Cannot modify through pointer | Cannot reassign |

### 2. Const in Function Parameters

Use `const` when a function should read data without modifying it through the supplied pointer.

```c
void PrintArray(const int *array, size_t length);
```

This communicates the function's read-only intent and allows callers to pass pointers to const-qualified data.

### 3. Const and Volatile

| Qualifier        | Purpose                                                                      |
| ---------------- | ---------------------------------------------------------------------------- |
| `const`          | Prevents modification through a particular access path                       |
| `volatile`       | Makes accesses observable according to volatile-access rules                 |
| `const volatile` | Data is not modified through the qualified lvalue, but may change externally |

`volatile` does not provide atomicity or thread synchronization.

### 4. Restrict and Pointer Aliasing

`restrict` is an access contract that gives the compiler information about how objects are accessed through restricted pointers.

```c
void AddArrays(
    const int *restrict a,
    const int *restrict b,
    int *restrict result,
    size_t length
);
```

When the contract is followed, the compiler may use that information to optimize memory accesses.

**Important:** `restrict` does not prevent aliasing at runtime. Violating its access rules can result in undefined behavior.

## Tools and Technologies

| Tool                       | Purpose                      |
| -------------------------- | ---------------------------- |
| Clang                      | C compiler                   |
| Clangd                     | C language intelligence      |
| LLDB                       | Debugging                    |
| Make                       | Build automation             |
| AddressSanitizer           | Detecting memory errors      |
| UndefinedBehaviorSanitizer | Detecting undefined behavior |

## Build System

Build and run individual exercises using the Makefile.

```bash
# Build all exercises
make

# Run a specific exercise
make run N=1

# Run an exercise with sanitizers
make san N=16

# Clean generated files
make clean
```

## Key Takeaways

- `const` improves interface clarity and protects data from unintended modification through qualified access paths.
- Pointer qualification depends on where `const` appears in the declaration.
- `const` is useful throughout function interfaces, arrays, structures, and API design.
- `volatile` and `const` serve different purposes and can be combined.
- `restrict` communicates pointer-based memory access contracts.
- Correct use of `restrict` can enable compiler optimizations, but it requires the programmer to obey its rules.
- Neither qualifier replaces proper memory management or pointer safety practices.
