#include <stdio.h>
#include <string.h>

int main(void) {
    // --------------------------------------------------
    // 1. Basic strncpy()
    // --------------------------------------------------

    char source[] = "Hello";
    char destination[20];

    // Copy at most 10 characters.
    // Since source is shorter, the remaining bytes
    // are padded with '\0'.
    strncpy(destination, source, 10);

    printf("Source: %s\n", source);
    printf("Destination: %s\n", destination);

    // --------------------------------------------------
    // 2. Copying exactly the source length
    // --------------------------------------------------

    char exact[6];

    // "Hello" contains five characters.
    // strncpy copies five characters, but does not
    // append another terminator because n is 5.
    strncpy(exact, source, 5);

    // This destination is not null-terminated yet.
    // Add the terminator explicitly.
    exact[5] = '\0';

    printf("Exact copy: %s\n", exact);

    // --------------------------------------------------
    // 3. Truncating a longer source
    // --------------------------------------------------

    char longSource[] = "Programming";
    char truncated[6];

    // Only the first five characters are copied.
    strncpy(truncated, longSource, sizeof truncated - 1);

    // Reserve the final byte for the null terminator.
    truncated[sizeof truncated - 1] = '\0';

    printf("Truncated copy: %s\n", truncated);

    // --------------------------------------------------
    // 4. Source exactly matches the copy limit
    // --------------------------------------------------

    char exactSource[] = "Cat";
    char exactLimit[3];

    // Copies all three characters.
    // No null terminator is appended.
    strncpy(exactLimit, exactSource, sizeof exactLimit);

    printf("Exact limit copied: ");

    // Use a precision to avoid reading beyond the array.
    printf("%.*s\n", (int)sizeof exactLimit, exactLimit);

    // --------------------------------------------------
    // 5. Padding behavior
    // --------------------------------------------------

    char padded[10];

    memset(padded, 'X', sizeof padded);

    // Copies "Cat" and fills the remaining bytes
    // within the specified count with '\0'.
    strncpy(padded, "Cat", sizeof padded);

    printf("Padded string: %s\n", padded);

    // --------------------------------------------------
    // 6. Copying an empty string
    // --------------------------------------------------

    char empty[10];

    memset(empty, 'A', sizeof empty);

    strncpy(empty, "", sizeof empty);

    printf("Empty copy: \"%s\"\n", empty);

    // --------------------------------------------------
    // 7. Correct bounded copy pattern
    // --------------------------------------------------

    char input[] = "C Standard Library";
    char safe[10];

    // Reserve one byte for '\0'.
    size_t capacity = sizeof safe;
    size_t copyLength = strlen(input);

    if (copyLength >= capacity) {
        copyLength = capacity - 1;
    }

    memcpy(safe, input, copyLength);
    safe[copyLength] = '\0';

    printf("Bounded copy: %s\n", safe);

    // --------------------------------------------------
    // 8. Incorrect assumption about termination
    // --------------------------------------------------

    char unsafe[5];

    // The source is longer than the destination.
    // strncpy copies exactly five characters.
    // No '\0' is written.
    strncpy(unsafe, "Hello World", sizeof unsafe);

    // unsafe is not a valid C string.
    //
    // Expected outcome if passed to %s:
    // Undefined behavior. printf may read beyond
    // the array, display extra garbage characters,
    // or crash.
    //
    // Uncomment only when testing with sanitizers:
    //
    // printf("%s\n", unsafe);

    return 0;
}
