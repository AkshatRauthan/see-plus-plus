#include <stdio.h>

int main(void) {
    char message[] = "Hello";

    // ----------------------------------------------
    // 1. Traversal using array indexing
    // ----------------------------------------------

    printf("Array indexing:\n");

    // Start at index 0 and continue until '\0'.
    for (size_t i = 0; message[i] != '\0'; i++) {
        char currentCharacter = message[i];

        printf("Index %zu: %c\n", i, currentCharacter);
    }

    // ----------------------------------------------
    // 2. Traversal using pointer arithmetic
    // ----------------------------------------------

    printf("\nPointer arithmetic:\n");

    // A pointer can reference the first character of the array.
    char *ptr = message;

    // Dereference the pointer to read each character.
    // Incrementing the pointer moves it to the next char.
    while (*ptr != '\0') {
        char currentCharacter = *ptr;

        printf("%c ", currentCharacter);

        ptr++;
    }

    printf("\n");

    // ----------------------------------------------
    // 3. Traversal using a separate pointer
    // ----------------------------------------------

    printf("\nPointer traversal with original pointer preserved:\n");

    char *start = message;
    char *current = start;

    size_t index = 0;

    while (*current != '\0') {
        char currentCharacter = *current;

        printf("Character %zu: %c\n", index, currentCharacter);

        current++;
        index++;
    }

    // start still points to the beginning of the string.
    printf("\nOriginal string: %s\n", start);

    // ----------------------------------------------
    // 4. Reverse traversal using array indices
    // ----------------------------------------------

    printf("\nReverse traversal:\n");

    // Find the length manually.
    size_t length = 0;

    while (message[length] != '\0') {
        length++;
    }

    // Start from the last character and move toward index 0.
    for (size_t i = length; i > 0; i--) {
        char currentCharacter = message[i - 1];

        printf("%c ", currentCharacter);
    }

    printf("\n");

    // ----------------------------------------------
    // 5. Count characters during traversal
    // ----------------------------------------------

    size_t characterCount = 0;
    size_t vowelCount = 0;

    for (size_t i = 0; message[i] != '\0'; i++) {
        char currentCharacter = message[i];

        characterCount++;

        // Count vowels using the current character.
        if (currentCharacter == 'a' ||
            currentCharacter == 'e' ||
            currentCharacter == 'i' ||
            currentCharacter == 'o' ||
            currentCharacter == 'u' ||
            currentCharacter == 'A' ||
            currentCharacter == 'E' ||
            currentCharacter == 'I' ||
            currentCharacter == 'O' ||
            currentCharacter == 'U') {
            vowelCount++;
        }
    }

    printf("\nTotal characters: %zu\n", characterCount);
    printf("Vowels: %zu\n", vowelCount);

    return 0;
}
