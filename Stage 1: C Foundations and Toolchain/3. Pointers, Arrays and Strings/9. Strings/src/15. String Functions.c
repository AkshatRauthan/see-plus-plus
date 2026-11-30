#include <stdio.h>
#include <string.h>

int main(void) {
    // --------------------------------------------------
    // 1. strlen() - String length
    // --------------------------------------------------

    char text[] = "Hello World";

    // strlen counts characters before '\0'.
    printf("Length: %zu\n", strlen(text));

    // sizeof measures the entire array including '\0'.
    printf("Array size: %zu\n", sizeof text);

    // --------------------------------------------------
    // 2. strcpy() - String copying
    // --------------------------------------------------

    char source[] = "Programming";
    char destination[30];

    // Destination must have enough space.
    strcpy(destination, source);

    printf("Copied: %s\n", destination);

    // --------------------------------------------------
    // 3. strcat() - String concatenation
    // --------------------------------------------------

    char greeting[30] = "Hello";

    // Append to the existing destination string.
    strcat(greeting, " World");

    printf("Concatenated: %s\n", greeting);

    // --------------------------------------------------
    // 4. strcmp() - String comparison
    // --------------------------------------------------

    char first[] = "Apple";
    char second[] = "Apple";
    char third[] = "Banana";

    // strcmp returns 0 when strings are equal.
    printf("Equal comparison: %d\n",
           strcmp(first, second) == 0);

    // Only the sign of a nonzero strcmp result is guaranteed.
    printf("Different comparison: %d\n",
           strcmp(first, third) < 0);

    // --------------------------------------------------
    // 5. strchr() - Character searching
    // --------------------------------------------------

    char *character = strchr(text, 'W');

    if (character != NULL) {
        printf("Found character: %c\n", *character);
        printf("Character position: %td\n", character - text);
    }

    // --------------------------------------------------
    // 6. strstr() - Substring searching
    // --------------------------------------------------

    char *substring = strstr(text, "World");

    if (substring != NULL) {
        printf("Found substring: %s\n", substring);
    }

    // --------------------------------------------------
    // 7. strncmp() - Limited comparison
    // --------------------------------------------------

    // Compare only the first 3 characters.
    int limitedComparison = strncmp("Programming", "Program", 3);

    printf("Limited comparison equal: %d\n",
           limitedComparison == 0);

    // --------------------------------------------------
    // 8. strnlen alternative - bounded manual length
    // --------------------------------------------------

    // strnlen() is not part of ISO C11, so implement
    // a bounded length calculation manually.
    char bounded[] = "Hello";
    size_t maxLength = 3;
    size_t length = 0;

    while (length < maxLength && bounded[length] != '\0') {
        length++;
    }

    printf("Bounded length: %zu\n", length);

    // --------------------------------------------------
    // 9. memset() - Filling memory
    // --------------------------------------------------

    char buffer[10];

    // Fill all bytes with zero.
    memset(buffer, 0, sizeof buffer);

    // Buffer is now filled with zero bytes.
    printf("Buffer initialized: %d\n", buffer[0]);

    // --------------------------------------------------
    // 10. memcmp() - Comparing memory
    // --------------------------------------------------

    char memoryA[] = {1, 2, 3, 4};
    char memoryB[] = {1, 2, 3, 4};
    char memoryC[] = {1, 2, 3, 5};

    // Compare exactly 4 bytes.
    printf("Memory equal: %d\n",
           memcmp(memoryA, memoryB, sizeof memoryA) == 0);

    printf("Memory different: %d\n",
           memcmp(memoryA, memoryC, sizeof memoryA) != 0);

    // --------------------------------------------------
    // 11. memcpy() - Memory copying
    // --------------------------------------------------

    char copy[sizeof memoryA];

    // Copy the raw bytes of memoryA.
    memcpy(copy, memoryA, sizeof memoryA);

    printf("Copied first byte: %d\n", copy[0]);

    // --------------------------------------------------
    // 12. memmove() - Overlapping memory copying
    // --------------------------------------------------

    char overlapping[] = "ABCDE";

    // memmove safely handles overlapping regions.
    // Move 4 characters one position to the right.
    memmove(overlapping + 1, overlapping, 4);

    // Restore the null terminator after the moved data.
    overlapping[5] = '\0';

    printf("Overlapping copy: %s\n", overlapping);

    return 0;
}
