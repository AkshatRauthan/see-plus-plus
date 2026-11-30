#include <stdio.h>
#include <string.h>

int main(void) {
    // --------------------------------------------------
    // 1. Pointer to a character array
    // --------------------------------------------------

    char message[] = "Hello";
    char *ptr = message;

    // The array decays to a pointer to its first element.
    printf("String: %s\n", ptr);
    printf("First character: %c\n", *ptr);
    printf("Second character: %c\n", *(ptr + 1));

    // --------------------------------------------------
    // 2. Pointer traversal
    // --------------------------------------------------

    printf("\n=== Pointer Traversal ===\n");

    // Traverse the string using pointer increment.
    char *current = message;

    while (*current != '\0') {
        printf("%c ", *current);
        current++;
    }

    putchar('\n');

    // --------------------------------------------------
    // 3. Pointer arithmetic
    // --------------------------------------------------

    printf("\n=== Pointer Arithmetic ===\n");

    // Pointer offsets access individual characters.
    printf("ptr + 0: %c\n", *(ptr + 0));
    printf("ptr + 1: %c\n", *(ptr + 1));
    printf("ptr + 2: %c\n", *(ptr + 2));
    printf("ptr + 3: %c\n", *(ptr + 3));
    printf("ptr + 4: %c\n", *(ptr + 4));

    // Pointer subtraction gives the distance
    // between two pointers within the same array.
    char *end = message + strlen(message);

    printf("String length: %td\n", end - ptr);

    // --------------------------------------------------
    // 4. Pointer reassignment
    // --------------------------------------------------

    printf("\n=== Pointer Reassignment ===\n");

    char first[] = "Hello";
    char second[] = "World";

    char *word = first;

    printf("Before reassignment: %s\n", word);

    // Reassign the pointer to another array.
    word = second;

    printf("After reassignment: %s\n", word);

    // Reassigning the pointer doesn't copy the string.
    // Both arrays still exist independently.

    // --------------------------------------------------
    // 5. Modifying a string through a pointer
    // --------------------------------------------------

    printf("\n=== Modification Through Pointer ===\n");

    char mutableString[] = "Cat";
    char *mutablePtr = mutableString;

    // The pointer refers to a modifiable character array.
    *mutablePtr = 'B';
    *(mutablePtr + 1) = 'a';

    printf("Modified string: %s\n", mutableString);

    // --------------------------------------------------
    // 6. Pointer to a string literal
    // --------------------------------------------------

    printf("\n=== String Literal Pointer ===\n");

    const char *literalPtr = "Programming";

    // Pointer arithmetic can read the literal.
    printf("Literal: %s\n", literalPtr);
    printf("First character: %c\n", *literalPtr);
    printf("Character at index 3: %c\n", *(literalPtr + 3));

    // The pointer can be reassigned because the pointer
    // itself is not const.
    literalPtr = "C Language";

    printf("Reassigned literal pointer: %s\n", literalPtr);

    // Modifying the literal through a pointer is UB.
    // literalPtr[0] = 'X'; // May crash or appear to work.

    // --------------------------------------------------
    // 7. Pointer vs. array
    // --------------------------------------------------

    printf("\n=== Pointer vs Array ===\n");

    char array[] = "Hello";
    char *arrayPointer = array;

    // sizeof array measures the entire character array.
    // sizeof arrayPointer measures the pointer itself.
    printf("Array size: %zu\n", sizeof array);
    printf("Pointer size: %zu\n", sizeof arrayPointer);

    printf("Array length: %zu\n", strlen(array));

    // --------------------------------------------------
    // 8. Pointer indexing
    // --------------------------------------------------

    printf("\n=== Pointer Indexing ===\n");

    char *indexPointer = message;

    // Pointer indexing uses the same syntax as arrays.
    printf("index 0: %c\n", indexPointer[0]);
    printf("index 1: %c\n", indexPointer[1]);
    printf("index 2: %c\n", indexPointer[2]);

    // These are equivalent:
    // indexPointer[i]
    // *(indexPointer + i)

    // --------------------------------------------------
    // 9. Pointer to pointer
    // --------------------------------------------------

    printf("\n=== Pointer to Pointer ===\n");

    char *stringPointer = message;
    char **doublePointer = &stringPointer;

    // Dereferencing once gives the char pointer.
    printf("String: %s\n", *doublePointer);

    // Dereferencing twice gives the first character.
    printf("First character: %c\n", **doublePointer);

    // Change where the original pointer points.
    *doublePointer = second;

    printf("Reassigned through double pointer: %s\n",
           stringPointer);

    return 0;
}
