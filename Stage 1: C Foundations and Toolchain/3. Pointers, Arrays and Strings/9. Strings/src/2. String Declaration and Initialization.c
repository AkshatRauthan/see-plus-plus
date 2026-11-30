#include <stdio.h>

int main(void) {
    // 1. Array initialized from a string literal.
    // The compiler automatically appends '\0'.
    char greeting[] = "Hello";

    printf("String literal initialization: %s\n", greeting);

    // 2. Explicit array capacity.
    // Remaining elements are zero-initialized.
    char message[10] = "Hi";

    printf("Fixed-size array: %s\n", message);
    printf("Message capacity: %zu bytes\n", sizeof message);

    // 3. Explicit character initialization.
    // We must include the null terminator ourselves.
    char language[] = {'C', ' ', 'L', 'a', 'n', 'g', '\0'};

    printf("Character initialization: %s\n", language);

    // 4. Partial initialization.
    // Unspecified remaining elements are zero-initialized.
    char partial[10] = {'C', 'a', 't'};

    printf("Partial initialization: %s\n", partial);
    printf("Partial array capacity: %zu bytes\n", sizeof partial);

    // 5. Empty string.
    // A valid empty string contains only '\0'.
    char empty[] = "";

    printf("Empty string: \"%s\"\n", empty);
    printf("Empty string storage: %zu byte(s)\n", sizeof empty);

    // 6. Pointer to a string literal.
    // Treat the literal as read-only.
    const char *literalPtr = "Hello Pointer";

    printf("String literal through pointer: %s\n", literalPtr);

    // 7. Modifiable array copied from a string literal.
    char mutableString[] = "Mutable";

    mutableString[0] = 'C';

    printf("Modified array: %s\n", mutableString);

    // 8. Pointer reassignment.
    // The pointer can be redirected to another string literal.
    literalPtr = "Changed Literal";

    printf("Reassigned pointer: %s\n", literalPtr);

    // 9. Unsafe string literal modification.
    // Expected: Usually compiles, possibly with a warning.
    // Runtime: Undefined behavior; may crash (e.g. segfault).
    //
    // char *unsafePtr = "Hello";
    // unsafePtr[0] = 'Y';

    // 10. Array vs pointer size.
    char arrayString[] = "Hello";
    const char *pointerString = "Hello";

    size_t arraySize = sizeof arrayString;
    size_t pointerSize = sizeof pointerString;

    printf("\nArray size: %zu bytes\n", arraySize);
    printf("Pointer size: %zu bytes\n", pointerSize);

    return 0;
}
