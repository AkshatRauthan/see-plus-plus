 <div align="center">

# Project: Wordfreq

**A command-line word frequency analyzer written in C**

</div>

---

## Project Overview

Wordfreq is a command-line application that analyzes text and reports how frequently each word occurs.

It reads input from a file or standard input, tokenizes alphabetic sequences, normalizes words to lowercase, counts occurrences using dynamically allocated memory, and sorts the results by frequency.

This project combines concepts from pointers, arrays, strings, dynamic memory allocation, file operations, function pointers, callbacks, and command-line argument parsing.

## Learning Objectives

- Read text from files and standard input.
- Work with dynamically allocated text buffers.
- Tokenize and normalize strings.
- Manage dynamically growing data structures.
- Count and organize word frequencies.
- Use `qsort()` with a custom comparator.
- Parse command-line options with `getopt()`.
- Handle allocation failures and invalid input.
- Apply memory safety and cleanup practices.
- Integrate multiple C modules into a complete application.

## Topics Covered

| No. | Source File | Topics |
|---:|---|---|
| 1 | `1. Wordfreq Input and File Reading.c` | `fopen`, `fgetc`, `fread`, standard input, file errors |
| 2 | `2. Dynamic Text Buffer.c` | `malloc`, `realloc`, buffer growth, `SIZE_MAX`, null termination |
| 3 | `3. Word Tokenization.c` | Tokenization, character classification, dynamic string arrays |
| 4 | `4. Word Normalization.c` | `tolower`, case normalization, writable strings, `strcmp` |
| 5 | `5. Word Count Data Structures.c` | Structures, string ownership, frequency counters |
| 6 | `6. Dynamic Word Table.c` | Dynamic arrays, capacity management, allocation |
| 7 | `7. Word Frequency Counting.c` | Word lookup, frequency updates, duplicate detection |
| 8 | `8. Sorting Word Frequencies.c` | `qsort`, comparator functions, sorting rules |
| 9 | `9. Displaying Word Frequencies.c` | Formatted output, percentages, top-N results |
| 10 | `10. Wordfreq Command Line Interface.c` | `getopt`, option parsing, numeric validation |
| 11 | `11. Error Handling and Edge Cases.c` | Input validation, overflow checks, cleanup, testing |
| 12 | `12. Wordfreq Integration.c` | Complete application, module integration, CLI workflow |

## Final Application

The integrated application supports the following options:

| Option | Description |
|---|---|
| `-n NUMBER` | Display the top NUMBER words |
| `-h` | Display usage information |
| `FILE` | Read input from a specified file |
| No file | Read from standard input |

### Example

```bash
./build/12-Wordfreq-Integration sample.txt
```

Display only the top five words:

```bash
./build/12-Wordfreq-Integration -n 5 sample.txt
```

Read from standard input:

```bash
cat sample.txt | ./build/12-Wordfreq-Integration
```

Display help:

```bash
./build/12-Wordfreq-Integration -h
```

## Sorting Rules

Results are sorted using `qsort()`:

1. Higher frequency appears first.
2. Words with equal frequencies are sorted alphabetically.

## Build Requirements

- Linux
- Clang
- GNU Make
- Bash
- POSIX-compatible environment for `getopt()`

The project uses C11 with POSIX functionality for command-line parsing.

### Compiler Flags

```bash
-std=c11
-Wall
-Wextra
-Wpedantic
-Wconversion
-Wshadow
-g
```

## Build and Run

Build all exercises:

```bash
make
```

Run the integrated application:

```bash
make run ARGS="sample.txt"
```

Run with custom top-N:

```bash
make run ARGS="-n 5 sample.txt"
```

Run the edge-case tests:

```bash
make test
```

Build all exercises with AddressSanitizer and UndefinedBehaviorSanitizer:

```bash
make san
```

Remove generated binaries:

```bash
make clean
```

## Important Design Decisions

- Words are stored as individually allocated strings.
- The word table grows dynamically using `realloc()`.
- Input length is tracked separately from null termination.
- Character classification functions receive `unsigned char` values.
- Frequency counters are checked before incrementing.
- Allocation-size calculations are checked for overflow.
- `qsort()` uses a comparator that avoids unsigned subtraction.
- Owned memory is released through centralized cleanup functions.

## Limitations

- Tokenization is alphabetic and byte-oriented.
- Unicode-aware word segmentation is not implemented.
- Word lookup uses linear search, which can become slow for large numbers of unique words.
- The application reads the complete input into memory before processing it.
- The implementation is intended as a learning project rather than a production-scale text indexing engine.

## Key Takeaways

This project brings together several fundamental C programming concepts into a practical application. It demonstrates how to manage memory, process strings, organize data, use callbacks, handle errors, and build a command-line tool using Clang and Make.