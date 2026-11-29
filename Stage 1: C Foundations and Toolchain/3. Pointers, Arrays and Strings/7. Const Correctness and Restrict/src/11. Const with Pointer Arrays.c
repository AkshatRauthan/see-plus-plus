#include <stdio.h>

// Prints strings through pointers to constant characters.
// Neither the characters nor the pointer entries are modified.
static void PrintStrings(const char *strings[], size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%s\n", strings[i]);
    }

    // Modifying characters through strings is prohibited.
    // strings[0][0] = 'X'; // Compiler error.
}

int main(void) {
    // Array of pointers to constant characters.
    // Pointer entries can be reassigned, but characters
    // cannot be modified through these pointers.
    const char *names[] = {
        "Alice",
        "Bob",
        "Charlie"
    };

    size_t length = sizeof(names) / sizeof(names[0]);

    printf("Original names:\n");
    PrintStrings(names, length);

    // Reassigning a pointer entry is allowed.
    names[1] = "David";

    printf("\nAfter pointer reassignment:\n");
    PrintStrings(names, length);

    // The pointer entries themselves can be made constant,
    // but this requires a different declaration.
    // char *const fixedPointers[] = { ... };

    return 0;
}
