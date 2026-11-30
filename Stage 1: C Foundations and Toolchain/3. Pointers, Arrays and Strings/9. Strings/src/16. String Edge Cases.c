#include <stdio.h>
#include <string.h>

int main(void) {
    // --------------------------------------------------
    // 1. Empty string
    // --------------------------------------------------

    char empty[] = "";

    // An empty string still contains a null terminator.
    printf("Empty string length: %zu\n", strlen(empty));
    printf("Empty string size: %zu bytes\n", sizeof empty);

    // --------------------------------------------------
    // 2. Single-character string
    // --------------------------------------------------

    char single[] = "A";

    // One character + null terminator = 2 bytes.
    printf("Single string length: %zu\n", strlen(single));
    printf("Single string size: %zu bytes\n", sizeof single);

    // --------------------------------------------------
    // 3. Array with extra capacity
    // --------------------------------------------------

    char buffer[10] = "Hi";

    // Capacity is 10, but logical length is only 2.
    printf("Buffer length: %zu\n", strlen(buffer));
    printf("Buffer capacity: %zu\n", sizeof buffer);

    // --------------------------------------------------
    // 4. Emptying a string without clearing the array
    // --------------------------------------------------

    char message[20] = "Hello World";

    // Setting the first character to '\0' makes it empty.
    message[0] = '\0';

    // The remaining bytes still exist in memory,
    // but are no longer part of the logical string.
    printf("Cleared string: \"%s\"\n", message);
    printf("Cleared length: %zu\n", strlen(message));

    // --------------------------------------------------
    // 5. Embedded null character
    // --------------------------------------------------

    char embedded[] = {
        'C', 'o', 'd', 'e', '\0',
        'L', 'a', 'n', 'g', 'u', 'a', 'g', 'e', '\0'
    };

    // strlen stops at the first null character.
    printf("Embedded null length: %zu\n", strlen(embedded));
    printf("Visible string: %s\n", embedded);

    // The array still contains data after the first '\0'.
    printf("Bytes after first null: %c%c%c\n",
           embedded[5], embedded[6], embedded[7]);

    // --------------------------------------------------
    // 6. Exact capacity for a string
    // --------------------------------------------------

    // "Hello" requires exactly 6 bytes including '\0'.
    char exact[6] = "Hello";

    printf("Exact string: %s\n", exact);
    printf("Exact capacity: %zu\n", sizeof exact);

    // --------------------------------------------------
    // 7. Truncated string copying
    // --------------------------------------------------

    char source[] = "Programming";
    char truncated[5];

    // Copy only 4 characters.
    memcpy(truncated, source, 4);

    // Manually add a null terminator.
    truncated[4] = '\0';

    printf("Truncated string: %s\n", truncated);

    // --------------------------------------------------
    // 8. Zero-length memory operations
    // --------------------------------------------------

    char data[] = "Hello";

    // A zero-byte copy performs no byte copying.
    // Valid pointers are still supplied here.
    memcpy(data, data, 0);

    // A zero-length comparison compares no bytes.
    int comparison = memcmp(data, data, 0);

    printf("Zero-byte comparison: %d\n", comparison);

    // --------------------------------------------------
    // 9. Null pointer handling
    // --------------------------------------------------

    char *nullPointer = NULL;

    // strlen(NULL) is undefined behavior.
    // Passing NULL to %s is not portable either.
    //
    // Expected outcome if uncommented:
    // - May crash / segfault.
    // - May produce a sanitizer diagnostic.
    // - No behavior is guaranteed.
    //
    // printf("%zu\n", strlen(nullPointer));

    // Safe pointer check.
    if (nullPointer == NULL) {
        printf("Pointer is NULL\n");
    }

    // --------------------------------------------------
    // 10. Missing null terminator
    // --------------------------------------------------

    char invalidString[] = {'H', 'i'};

    // This array is NOT a valid C string.
    // strlen may read beyond the array looking for '\0'.
    //
    // Expected outcome:
    // - Garbage length
    // - Out-of-bounds read
    // - Possible crash
    // - ASan may detect the error
    //
    // printf("%zu\n", strlen(invalidString));

    // --------------------------------------------------
    // 11. Out-of-bounds string access
    // --------------------------------------------------

    char small[] = "Hi";

    // Valid indices: 0, 1, 2 (including '\0').
    // Index 3 is outside the array.
    //
    // Expected outcome:
    // - Undefined behavior
    // - May print garbage
    // - May crash
    // - ASan may detect stack-buffer-overflow
    //
    // printf("%c\n", small[3]);

    // --------------------------------------------------
    // 12. Writing beyond string capacity
    // --------------------------------------------------

    char limited[4] = "Cat";

    // The array has no space for an additional character
    // beyond its existing terminator.
    //
    // limited[3] = '!'; // Replaces '\0' — not overflow,
    //                     but makes it no longer terminated.
    //
    // limited[4] = '\0'; // Out-of-bounds write (UB).

    printf("Limited string: %s\n", limited);

    // --------------------------------------------------
    // 13. Character array vs string
    // --------------------------------------------------

    char characters[] = {'C', 'A', 'T'};

    // This is a character array, not a C string.
    // It has no null terminator.
    printf("Character array size: %zu\n", sizeof characters);

    // Safe: print exactly the number of array elements.
    printf("Characters: %.*s\n", (int)sizeof characters, characters);

    // Unsafe: %s requires a null-terminated string.
    // printf("%s\n", characters);

    return 0;
}
