#include <stdio.h>
#include <string.h>

int main(void) {
    // --------------------------------------------------
    // 1. Two-dimensional character array
    // --------------------------------------------------

    // Each row holds up to 20 bytes (including '\0').
    // All strings are stored directly inside the array.
    char fruits[3][20] = {
        "Apple",
        "Banana",
        "Orange"
    };

    printf("=== 2D Character Array ===\n");

    // Iterate through each row (each individual string).
    for (size_t i = 0; i < 3; i++) {
        printf("Fruit %zu: %s\n", i, fruits[i]);
    }

    // Each row is a separate mutable character array.
    fruits[0][0] = 'a';

    printf("Modified fruit: %s\n", fruits[0]);

    // --------------------------------------------------
    // 2. Array capacity and string length
    // --------------------------------------------------

    // sizeof fruits gives the size of the entire 2D array.
    // sizeof fruits[0] gives the capacity of one row.
    // strlen fruits[0] gives the actual string length.
    printf("\n=== Array Sizes ===\n");
    printf("Total array size: %zu bytes\n", sizeof fruits);
    printf("Row capacity: %zu bytes\n", sizeof fruits[0]);
    printf("Apple length: %zu\n", strlen(fruits[0]));

    // --------------------------------------------------
    // 3. Iterating through individual characters
    // --------------------------------------------------

    printf("\n=== Character Traversal ===\n");

    // Access every character in the first string.
    // Stop at its null terminator, not the row capacity.
    for (size_t i = 0; fruits[0][i] != '\0'; i++) {
        printf("%c ", fruits[0][i]);
    }

    putchar('\n');

    // --------------------------------------------------
    // 4. Array of character pointers
    // --------------------------------------------------

    // Each pointer refers to a string literal.
    // The pointers can be reassigned, but the literal
    // data must not be modified.
    const char *colors[] = {
        "Red",
        "Green",
        "Blue"
    };

    printf("\n=== Pointer Array ===\n");

    for (size_t i = 0; i < 3; i++) {
        printf("Color %zu: %s\n", i, colors[i]);
    }

    // Reassign one pointer to another string literal.
    colors[0] = "Yellow";

    printf("Reassigned color: %s\n", colors[0]);

    // --------------------------------------------------
    // 5. Mutable strings using pointer array
    // --------------------------------------------------

    // Each pointer refers to a separate mutable array.
    char first[] = "Cat";
    char second[] = "Dog";
    char third[] = "Bird";

    char *animals[] = {
        first,
        second,
        third
    };

    printf("\n=== Mutable Pointer Array ===\n");

    // Modify characters through the pointer array.
    animals[0][0] = 'B';

    printf("Modified animal: %s\n", animals[0]);

    // Reassign a pointer to another mutable array.
    animals[1] = first;

    printf("Reassigned animal: %s\n", animals[1]);

    // --------------------------------------------------
    // 6. Comparing storage sizes
    // --------------------------------------------------

    printf("\n=== Storage Comparison ===\n");

    // A 2D array stores all rows inline.
    // A pointer array stores pointers, not string contents.
    printf("2D array size: %zu bytes\n", sizeof fruits);
    printf("Pointer array size: %zu bytes\n", sizeof colors);

    return 0;
}
