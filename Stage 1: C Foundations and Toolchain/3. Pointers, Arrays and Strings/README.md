<div align="center">
  <h1>Module 3: Pointers, Arrays and Strings</h1>
  Exploring pointers, memory addresses, arrays, multidimensional data, C strings, memory operations, function pointers, and callback-based programming.
</div>

---

## Module Overview

This module focuses on understanding how C handles memory addresses, pointers, arrays, strings, and function references.

It begins with pointer fundamentals and progresses through pointer declarations, pointer arithmetic, arrays, multidimensional arrays, and pointers to pointers.

The concepts are then extended through `const` correctness, `restrict` qualifiers, pointer safety, and undefined behavior. The remaining parts explore C strings, standard string and memory library functions, function pointers, and callbacks.

The module concludes with Wordfreq, a command-line word frequency analyzer that combines the concepts covered throughout the module.

It is divided into twelve parts:

| Part | Topic | Description |
|---:|---|---|
| 1 | Pointer Fundamentals | Understanding memory addresses, pointer variables, dereferencing, and pointer types. |
| 2 | Pointer Declarations | Exploring pointer declarations, pointer types, multiple indirection, and declaration interpretation. |
| 3 | Pointer Arithmetic | Understanding pointer increment, decrement, subtraction, comparisons, and byte-level arithmetic. |
| 4 | Arrays and Pointers | Exploring array-to-pointer conversion, array indexing, pointer-based traversal, and arrays of pointers. |
| 5 | Multidimensional Arrays | Understanding multidimensional arrays, row-major layout, column-major traversal, and pointers to arrays. |
| 6 | Pointers to Pointers | Exploring double pointers, multiple indirection, dynamic pointer relationships, and modifying caller pointers. |
| 7 | Const Correctness and Restrict | Understanding pointer qualifiers, read-only access, restricted pointers, aliasing, and optimization. |
| 8 | Pointer Safety and Undefined Behavior | Examining dangling pointers, null pointers, uninitialized pointers, out-of-bounds access, and invalid pointer operations. |
| 9 | C Strings | Understanding null-terminated strings, character arrays, string literals, and string manipulation. |
| 10 | String and Memory Library | Exploring standard string and memory functions from `<string.h>`. |
| 11 | Function Pointers and Callbacks | Understanding function pointer declarations, callback functions, generic callbacks, and dispatch tables. |
| 12 | Project: Wordfreq | Building a command-line word frequency analyzer using strings, pointers, dynamic memory, callbacks, and file handling. |

## Topics Covered

### 1. Pointer Fundamentals

Explored how pointers store memory addresses and how they provide indirect access to objects.

- Understanding memory addresses.
- Declaring pointer variables.
- Address-of operator (`&`).
- Indirection operator (`*`).
- Pointer initialization.
- Dereferencing pointers.
- Pointer types.
- Null pointers.
- Pointer size using `sizeof`.
- Pointers and object types.
- `void *` pointers.
- Converting between compatible pointer types.
- Passing pointers to functions.
- Modifying caller-owned objects through pointers.
- Understanding pointer relationships.

**Core operators**

| Operator | Name | Purpose |
|---|---|---|
| `&` | Address-of | Obtains the address of an object. |
| `*` | Indirection | Accesses the object pointed to by a pointer. |
| `sizeof` | Size operator | Determines the size of a type or object. |

**Core concepts**

| Concept | Purpose |
|---|---|
| Pointer | An object that stores a pointer value identifying another object or function. |
| Dereferencing | Accessing the pointed-to object. |
| Null pointer | A pointer value that does not point to an object or function. |
| `void *` | Generic object pointer type. |
| Pointer type | Determines the type of object accessed through dereferencing and pointer arithmetic. |

**Example: Basic pointer operations**

```c
#include <stdio.h>

int main(void) {
    int value = 100;

    int *pointer = &value;

    printf("Value: %d\n", value);
    printf("Address: %p\n", (void *)pointer);
    printf("Dereferenced: %d\n", *pointer);

    *pointer = 200;

    printf("Updated value: %d\n", value);

    return 0;
}
```

**Key takeaways**

- Pointers store addresses rather than the objects' values.
- The address-of operator obtains an object's address.
- Dereferencing provides access to the pointed-to object.
- Pointer types determine how pointed-to memory is interpreted.
- A pointer must be initialized with a valid pointer value before it is dereferenced.
- `void *` allows generic object-pointer handling but must be converted to an appropriate object pointer before dereferencing.

### 2. Pointer Declarations

Explored how pointer declarations are interpreted and how different pointer types represent different levels of indirection.

- Pointer declaration syntax.
- Pointer initialization.
- Multiple pointer declarations.
- Pointers to different fundamental types.
- Multiple levels of indirection.
- Pointer-to-pointer declarations.
- Pointers to arrays.
- Array of pointers.
- Function pointer declaration syntax.
- Understanding `const` in pointer declarations.
- Reading complex pointer declarations.
- Declaration and initialization differences.

**Common pointer declarations**

| Declaration | Meaning |
|---|---|
| `int *pointer` | Pointer to an integer. |
| `int **pointer` | Pointer to a pointer to an integer. |
| `int ***pointer` | Pointer to a pointer to a pointer to an integer. |
| `int (*pointer)[4]` | Pointer to an array of four integers. |
| `int *array[4]` | Array of four pointers to integers. |
| `void *pointer` | Generic object pointer. |
| `const int *pointer` | Pointer to constant integer data. |
| `int *const pointer` | Constant pointer to integer data. |

**Key takeaways**

- Pointer declarations describe both the pointer type and the pointed-to type.
- Parentheses can change the meaning of a declaration.
- An array of pointers and a pointer to an array are different types.
- Multiple indirection levels provide access to nested pointer relationships.
- Understanding declaration syntax is essential when working with complex C APIs.

### 3. Pointer Arithmetic

Explored how pointer arithmetic operates relative to the size of the pointed-to type.

- Pointer increment and decrement.
- Addition and subtraction with integers.
- Pointer subtraction.
- Pointer comparisons.
- Pointer traversal.
- Array boundaries.
- One-past-the-end pointers.
- Pointer arithmetic with different data types.
- Byte-level pointer arithmetic.
- Character pointers.
- Pointer arithmetic with `unsigned char *`.
- Pointer arithmetic restrictions.
- Pointer arithmetic and undefined behavior.

**Pointer arithmetic operations**

| Operation | Expression | Purpose |
|---|---|---|
| Increment | `pointer++` | Advances to the next element. |
| Decrement | `pointer--` | Moves to the previous element. |
| Addition | `pointer + n` | Advances by `n` elements. |
| Subtraction | `pointer - n` | Moves backward by `n` elements. |
| Pointer difference | `end - start` | Determines the element distance between pointers into the same array. |
| Dereferencing | `*pointer` | Accesses the pointed-to element. |

**Important distinction**

Pointer arithmetic is scaled by the size of the pointed-to type.

```c
int numbers[] = {10, 20, 30, 40};

int *pointer = numbers;

printf("%d\n", *pointer);
printf("%d\n", *(pointer + 1));
```

For an `int *`, incrementing the pointer advances by `sizeof(int)` bytes.

For an `unsigned char *`, incrementing advances by one byte.

**Key takeaways**

- Pointer arithmetic operates in units of pointed-to elements.
- Pointer subtraction is defined for pointers into the same array object, including its one-past position.
- One-past-the-end pointers may be formed but must not be dereferenced.
- Pointer arithmetic outside permitted array boundaries causes undefined behavior.
- `unsigned char *` is useful for examining an object's byte representation.

### 4. Arrays and Pointers

Explored the relationship between arrays and pointers, including array indexing, array decay, pointer-based traversal, and arrays containing pointers.

- Array declarations and initialization.
- Array indexing.
- Array-to-pointer conversion.
- Array decay in expressions.
- Pointer-based array traversal.
- Pointer indexing.
- Array parameters in functions.
- Passing arrays to functions.
- Array length calculation.
- Arrays of pointers.
- Character pointer arrays.
- Pointer arrays versus multidimensional arrays.
- Difference between arrays and pointers.
- `sizeof` with arrays and pointers.

**Array and pointer differences**

| Feature | Array | Pointer |
|---|---|---|
| Storage | Contains its elements. | Stores a pointer value. |
| Assignment | Cannot be assigned as a whole. | Can be reassigned. |
| `sizeof` | Gives the total array size when applied directly to an array object. | Gives the pointer object's size. |
| Increment | Array name is not a modifiable pointer. | Pointer can be incremented when valid. |
| Function parameter | Adjusted to a pointer parameter in a function declaration. | Passed as a pointer value. |

**Example: Array traversal using pointers**

```c
#include <stdio.h>

int main(void) {
    int numbers[] = {10, 20, 30, 40, 50};

    size_t count = sizeof(numbers) / sizeof(numbers[0]);

    int *pointer = numbers;

    for (size_t i = 0; i < count; i++) {
        printf("%d\n", *(pointer + i));
    }

    return 0;
}
```

**Key takeaways**

- Arrays and pointers are related but are not interchangeable.
- Array expressions commonly convert to pointers to their first elements.
- Array indexing is defined in terms of pointer arithmetic.
- Array parameters do not preserve the original array's size.
- `sizeof` must be applied in the correct context to obtain an array's size.

### 5. Multidimensional Arrays

Explored multidimensional arrays and how their elements are arranged in memory.

- Two-dimensional arrays.
- Three-dimensional arrays.
- Array initialization.
- Row-major memory layout.
- Column-major traversal.
- Nested array indexing.
- Pointers to arrays.
- Multidimensional array parameters.
- Array dimensions and element offsets.
- Linear memory traversal.
- Manual row and column indexing.
- Memory address calculations.
- Comparing row-major and column-major traversal.

**Row-major and column-major traversal**

| Layout / Traversal | Description |
|---|---|
| Row-major | C stores multidimensional array elements with the last subscript varying fastest. |
| Column-major traversal | Visits elements by moving through rows for each column. This is a traversal order, not C's physical storage layout. |

**Example: Two-dimensional array**

```c
#include <stdio.h>

int main(void) {
    int matrix[3][4] = {
        {10, 20, 30, 40},
        {50, 60, 70, 80},
        {90, 100, 110, 120}
    };

    for (size_t row = 0; row < 3; row++) {
        for (size_t column = 0; column < 4; column++) {
            printf("%4d", matrix[row][column]);
        }

        printf("\n");
    }

    return 0;
}
```

**Memory layout**

For a `3 × 4` integer array, C stores the elements in this order:

```text
10  20  30  40
50  60  70  80
90 100 110 120
```

**Key takeaways**

- C multidimensional arrays are arrays of arrays.
- C uses row-major storage.
- Column-major traversal does not change the physical memory layout.
- Pointer-to-array types preserve the dimensions needed for indexing.
- Understanding memory layout helps with pointer arithmetic and efficient traversal.

### 6. Pointers to Pointers

Explored multiple levels of indirection and how pointers can be used to modify pointer variables owned by callers.

- Pointer-to-pointer declarations.
- Double pointer dereferencing.
- Multiple indirection levels.
- Modifying caller-owned pointer variables.
- Dynamic allocation through double pointers.
- Arrays of pointers.
- Command-line argument arrays.
- Pointer-to-pointer function parameters.
- Pointer relationships and memory diagrams.
- Double pointer safety.

**Common declarations**

| Declaration | Meaning |
|---|---|
| `int *pointer` | Pointer to integer. |
| `int **pointer` | Pointer to integer pointer. |
| `int ***pointer` | Pointer to integer double pointer. |
| `char **argv` | Pointer to a character pointer, commonly used for argument vectors. |

**Example: Modifying a caller's pointer**

```c
#include <stdio.h>
#include <stdlib.h>

static int AllocateInteger(int **result) {
    if (result == NULL) {
        return -1;
    }

    *result = malloc(sizeof(**result));

    if (*result == NULL) {
        return -1;
    }

    **result = 100;

    return 0;
}

int main(void) {
    int *value = NULL;

    if (AllocateInteger(&value) != 0) {
        fprintf(stderr, "Allocation failed.\n");
        return 1;
    }

    printf("Value: %d\n", *value);

    free(value);

    return 0;
}
```

**Key takeaways**

- A double pointer stores the address of another pointer.
- Multiple dereferencing operations access different levels of indirection.
- Passing a pointer's address allows a function to modify the caller's pointer variable.
- Dynamic allocation APIs commonly use pointer-to-pointer parameters when returning allocated objects through output parameters.
- Every allocated object must have a clearly defined owner and cleanup responsibility.

### 7. Const Correctness and Restrict

Explored pointer qualifiers and how they express restrictions on modifying objects and accessing memory through different pointers.

- Pointer to constant data.
- Constant pointer.
- Constant pointer to constant data.
- Pointer qualifier placement.
- Passing read-only data to functions.
- Returning pointers to constant objects.
- `const` with arrays and strings.
- `restrict` qualified pointers.
- Restricted pointer parameters.
- Pointer aliasing.
- Aliasing rules.
- Compiler optimization implications.
- Practical `const` and `restrict` guidelines.

**Common `const` declarations**

| Declaration | Meaning |
|---|---|
| `const int *pointer` | Pointer to constant integer data. |
| `int const *pointer` | Equivalent to `const int *`. |
| `int *const pointer` | Constant pointer to integer data. |
| `const int *const pointer` | Constant pointer to constant integer data. |

**The `restrict` qualifier**

`restrict` is a type qualifier used to express a restricted association between pointer-based accesses to an object during a particular execution of a block.

It provides the compiler with information about pointer aliasing and can enable optimization when the associated requirements are satisfied.

**Example**

```c
#include <stddef.h>

static void AddArrays(
    size_t count,
    int *restrict result,
    const int *restrict left,
    const int *restrict right
) {
    for (size_t i = 0; i < count; i++) {
        result[i] = left[i] + right[i];
    }
}
```

**Key takeaways**

- `const` communicates restrictions on modification through a particular access path.
- `const` does not necessarily make the underlying object immutable.
- Pointer constness and pointed-to data constness are different.
- `restrict` provides aliasing-related guarantees to the compiler.
- Violating `restrict` requirements can result in undefined behavior.
- Pointer qualifiers should be used to make interfaces clearer and safer.

### 8. Pointer Safety and Undefined Behavior

Explored invalid pointer operations, object lifetime violations, and situations that can lead to undefined behavior.

- Null pointer dereferencing.
- Uninitialized pointers.
- Wild pointers.
- Dangling pointers.
- Returning pointers to local variables.
- Use-after-free.
- Double free.
- Invalid free.
- Out-of-bounds pointer access.
- One-past-the-end pointers.
- Invalid pointer arithmetic.
- Accessing objects outside their lifetime.
- Incorrect pointer conversions.
- Pointer alignment.
- Effective type and object access considerations.
- Memory leaks.
- Sanitizer diagnostics.
- Compiler warnings versus runtime failures.

**Common pointer errors**

| Error | Description | Possible result |
|---|---|---|
| Null dereference | Dereferencing a null pointer. | Undefined behavior; may cause a segmentation fault. |
| Uninitialized pointer | Using an indeterminate pointer value. | Undefined behavior; may crash or behave unpredictably. |
| Dangling pointer | Using a pointer after its target's lifetime ends. | Undefined behavior. |
| Use-after-free | Accessing dynamically allocated memory after `free()`. | Undefined behavior; may be detected by AddressSanitizer. |
| Double free | Releasing the same allocation more than once. | Undefined behavior; allocator may abort. |
| Out-of-bounds access | Accessing an element outside the array. | Undefined behavior. |
| Invalid free | Passing an invalid pointer to `free()`. | Undefined behavior. |
| Memory leak | Losing the last reference to an allocation without freeing it. | Memory remains allocated until process termination or allocator reclamation. |

**Diagnostic categories**

The exercises distinguish between:

- Compile-time errors.
- Compiler warnings.
- Runtime crashes and segmentation faults.
- Garbage or unpredictable output.
- Undefined behavior without visible symptoms.
- AddressSanitizer findings.
- UndefinedBehaviorSanitizer findings.

**Key takeaways**

- Undefined behavior does not guarantee a crash or compiler diagnostic.
- A program may appear to work despite containing invalid pointer operations.
- `static` storage duration can extend an object's lifetime, but does not make every pointer operation safe.
- `free()` ends the lifetime of an allocated object.
- Sanitizers help identify memory errors that ordinary execution may not reveal.
- Correct pointer lifetime management is essential for reliable C programs.

### 9. C Strings

Explored how strings are represented in C using character arrays and null terminators.

- Character arrays.
- String literals.
- Null terminators.
- String initialization.
- String length and array capacity.
- String traversal.
- Character-by-character processing.
- String input and output.
- String copying.
- String modification.
- String comparison.
- String concatenation.
- String arrays.
- Arrays of string pointers.
- String literal storage.
- String buffer sizing.
- String termination errors.
- Safe string handling.

**Core concepts**

| Concept | Purpose |
|---|---|
| Character array | Stores a sequence of characters. |
| String literal | Provides an array of characters with static storage duration. |
| Null terminator (`'\0'`) | Marks the end of a C string. |
| String length | Number of characters before the null terminator. |
| Buffer capacity | Total number of characters that can be stored in an array. |

**Example: Character array and string traversal**

```c
#include <stdio.h>

int main(void) {
    char text[] = "Hello, C!";

    for (size_t i = 0; text[i] != '\0'; i++) {
        printf("%c\n", text[i]);
    }

    return 0;
}
```

**Key takeaways**

- A C string is a null-terminated character sequence.
- A character array is not automatically a valid string.
- String buffers must have sufficient capacity for the terminating null character.
- String literals must not be modified.
- String length and buffer capacity are different concepts.
- Incorrect string termination can lead to out-of-bounds reads and undefined behavior.

### 10. String and Memory Library

Explored standard string and memory manipulation functions provided by `<string.h>`.

- String length using `strlen()`.
- String copying using `strcpy()` and `strncpy()`.
- String concatenation using `strcat()` and `strncat()`.
- String comparison using `strcmp()` and `strncmp()`.
- Character searching using `strchr()` and `strrchr()`.
- Substring searching using `strstr()`.
- String tokenization using `strtok()`.
- Memory copying using `memcpy()`.
- Overlapping memory movement using `memmove()`.
- Memory initialization using `memset()`.
- Memory comparison using `memcmp()`.
- Memory searching using `memchr()`.
- Structure memory operations.
- Implementing memory functions manually.
- String and memory library safety.

**Core string functions**

| Function | Purpose |
|---|---|
| `strlen()` | Calculates the length of a null-terminated string. |
| `strcpy()` | Copies a string into a destination buffer. |
| `strncpy()` | Copies up to a specified number of characters. |
| `strcat()` | Appends one string to another. |
| `strncat()` | Appends a limited number of characters. |
| `strcmp()` | Compares two strings. |
| `strncmp()` | Compares a specified number of characters. |
| `strchr()` | Finds the first occurrence of a character. |
| `strrchr()` | Finds the last occurrence of a character. |
| `strstr()` | Finds a substring. |
| `strtok()` | Splits a string into tokens. |

**Core memory functions**

| Function | Purpose |
|---|---|
| `memcpy()` | Copies a specified number of bytes. |
| `memmove()` | Moves bytes while supporting overlapping regions. |
| `memset()` | Fills a memory region with a byte value. |
| `memcmp()` | Compares two memory regions. |
| `memchr()` | Searches a memory region for a byte value. |

**Important distinctions**

| Functions | Important difference |
|---|---|
| `memcpy()` vs `memmove()` | `memcpy()` requires non-overlapping regions; `memmove()` supports overlap. |
| `strcpy()` vs `strncpy()` | `strncpy()` does not guarantee null termination when the source length reaches or exceeds the specified limit. |
| `strcmp()` vs `memcmp()` | `strcmp()` compares strings; `memcmp()` compares raw bytes. |
| `strlen()` vs `sizeof` | `strlen()` counts characters before the terminator; `sizeof` measures object size when applied directly to an array. |

**Example: Memory copying**

```c
#include <stdio.h>
#include <string.h>

int main(void) {
    char source[] = "Hello, C!";
    char destination[32];

    memcpy(destination, source, sizeof(source));

    printf("Copied string: %s\n", destination);

    return 0;
}
```

**Key takeaways**

- String functions operate on null-terminated character sequences.
- Memory functions operate on specified byte counts.
- Destination capacity must be sufficient for copying and concatenation.
- Overlapping memory regions require `memmove()` rather than `memcpy()`.
- `memset()` fills bytes, not typed integer elements.
- Structure padding and pointer members require care when copying or comparing raw object representations.

### 11. Function Pointers and Callbacks

Explored how functions can be referenced through pointers and passed to other functions as callbacks.

- Function pointer fundamentals.
- Function pointer declarations.
- Function pointers as function arguments.
- Function pointers as return values.
- Arrays of function pointers.
- Callback functions.
- Sorting with `qsort()`.
- Searching with `bsearch()`.
- Function pointer tables.
- Function pointers inside structures.
- Function pointers and state.
- Generic callbacks using `void *`.
- Event handling.
- Callback registration and execution.
- Function pointer safety.
- Callback-based calculator implementation.
- Practical function pointer guidelines.

**Function pointer declarations**

| Declaration | Meaning |
|---|---|
| `int (*operation)(int, int)` | Pointer to a function accepting two integers and returning an integer. |
| `void (*callback)(void)` | Pointer to a function accepting no arguments and returning nothing. |
| `int (*operations[4])(int, int)` | Array of four function pointers. |
| `int (*GetOperation(void))(int, int)` | Function returning a function pointer. |

**Core functions**

| Function | Purpose |
|---|---|
| `qsort()` | Sorts an array using a supplied comparison callback. |
| `bsearch()` | Searches a sorted array using a supplied comparison callback. |

**Example: Function pointer callback**

```c
#include <stdio.h>

static int Add(int left, int right) {
    return left + right;
}

static int Subtract(int left, int right) {
    return left - right;
}

static int Calculate(
    int left,
    int right,
    int (*operation)(int, int)
) {
    return operation(left, right);
}

int main(void) {
    printf("Addition: %d\n", Calculate(20, 10, Add));
    printf("Subtraction: %d\n", Calculate(20, 10, Subtract));

    return 0;
}
```

**Key takeaways**

- Function pointers store references to functions.
- Functions can be passed as arguments to other functions.
- Callbacks separate an operation's implementation from the code that invokes it.
- `qsort()` and `bsearch()` demonstrate standard-library callback usage.
- Function pointer types must match the function being called.
- Callback registration and execution require clear lifetime and ownership rules for associated state.

### 12. Project: Wordfreq

Developed Wordfreq, a command-line word frequency analyzer that combines pointer, array, string, dynamic memory, file handling, and callback concepts.

The project reads text from files or standard input, identifies words, normalizes them, counts occurrences, and displays the most frequent words.

**Core functionality**

- Reading from files and standard input.
- Dynamic text buffer allocation.
- Dynamic buffer growth using `realloc()`.
- Tokenizing alphabetic sequences.
- Normalizing words to lowercase.
- Managing dynamically allocated word strings.
- Implementing word count structures.
- Building a dynamically growing word table.
- Counting word frequencies.
- Detecting duplicate words.
- Sorting word frequencies using `qsort()`.
- Displaying the top N words.
- Calculating word frequency percentages.
- Parsing command-line options.
- Handling invalid arguments and input errors.
- Checking allocation failures and integer overflow.
- Releasing dynamically allocated memory.

**Project architecture**

The implementation progresses through twelve source files:

| No. | Source File | Responsibility |
|---:|---|---|
| 1 | `1. Wordfreq Input and File Reading.c` | Reads input from files or standard input. |
| 2 | `2. Dynamic Text Buffer.c` | Implements dynamically growing text buffers. |
| 3 | `3. Word Tokenization.c` | Splits text into individual words. |
| 4 | `4. Word Normalization.c` | Converts words to lowercase. |
| 5 | `5. Word Count Data Structures.c` | Defines and manages word count structures. |
| 6 | `6. Dynamic Word Table.c` | Implements a dynamically growing word table. |
| 7 | `7. Word Frequency Counting.c` | Finds words and updates their frequencies. |
| 8 | `8. Sorting Word Frequencies.c` | Sorts entries using `qsort()`. |
| 9 | `9. Displaying Word Frequencies.c` | Displays frequency results and percentages. |
| 10 | `10. Wordfreq Command Line Interface.c` | Parses command-line options. |
| 11 | `11. Error Handling and Edge Cases.c` | Tests edge cases and failure handling. |
| 12 | `12. Wordfreq Integration.c` | Integrates the complete application. |

**Command-line options**

| Option | Purpose |
|---|---|
| `-n NUMBER` | Displays the top NUMBER words. |
| `-h` | Displays application usage information. |
| `FILE` | Reads text from the specified file. |
| No file | Reads from standard input. |

**Example: Running Wordfreq**

```bash
# Analyze a file
./build/wordfreq sample.txt

# Display the top five words
./build/wordfreq -n 5 sample.txt

# Read from standard input
cat sample.txt | ./build/wordfreq -n 10

# Display help
./build/wordfreq -h
```

**Example output**

```text
Word frequencies
================
WORD                      FREQUENCY      PERCENT
----------------------------------------------------
c                                  4        19.05%
programming                        3        14.29%
in                                 2         9.52%

Total words:  21
Unique words: 16
Displayed:    3
```

**Key takeaways**

- Combined pointers, arrays, and string manipulation in a practical application.
- Applied dynamic memory allocation to manage variable-sized input and data structures.
- Used structures to organize word and frequency information.
- Implemented tokenization, normalization, lookup, and counting.
- Used `qsort()` with a custom comparator.
- Applied command-line parsing and file handling.
- Practiced error handling, overflow checks, and resource cleanup.
- Integrated individual exercises into a complete command-line application.

## Tools and Technologies

| Tool / Technology | Purpose |
|---|---|
| C (C11) | Programming language. |
| Clang | C compiler. |
| LLDB | Debugging. |
| GNU Make | Build automation. |
| POSIX `getopt()` | Command-line option parsing. |
| AddressSanitizer | Detecting memory errors. |
| UndefinedBehaviorSanitizer | Detecting undefined behavior. |
| Valgrind | Memory diagnostics. |
| Git | Version control. |
| Linux | Development environment. |

## Build and Testing

The individual exercise directories use GNU Make to automate compilation, execution, testing, and sanitizer builds.

Common commands:

```bash
# Build the exercises
make

# Run the application
make run

# Run tests
make test

# Build with AddressSanitizer and UndefinedBehaviorSanitizer
make san

# List source files
make list

# Remove generated files
make clean
```

For the Wordfreq project:

```bash
cd "12. Project: Wordfreq"

# Build all exercises
make

# Run the integrated application
make run ARGS="sample.txt"

# Display the top five words
make run ARGS="-n 5 sample.txt"

# Run edge-case tests
make test

# Build with sanitizers
make san

# Clean generated files
make clean
```

## Key Takeaways

Developed a strong understanding of pointers, memory addresses, dereferencing, pointer arithmetic, arrays, multidimensional arrays, and multiple levels of indirection.

Explored pointer qualifiers through `const` and `restrict`, examined object lifetimes and pointer safety, and learned to recognize common forms of undefined behavior.

Applied these concepts to C strings and standard string and memory library functions, including copying, concatenation, comparison, searching, tokenization, and raw memory operations.

Explored function pointers and callbacks, including callback-based sorting and searching, generic callback interfaces, function pointer tables, and event handling.

Applied the concepts through Wordfreq, a complete command-line application that reads text, tokenizes and normalizes words, manages dynamic memory, counts frequencies, sorts results, and handles errors.

Gained practical experience with pointer-based programming, memory representation, string processing, dynamic data structures, callbacks, file input, command-line interfaces, debugging, sanitizer-based validation, and modular C project development.