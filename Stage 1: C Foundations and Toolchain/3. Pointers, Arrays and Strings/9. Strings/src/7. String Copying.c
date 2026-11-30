#include <stdio.h>
#include <string.h>

int main(void) {
    // --------------------------------------------------
    // 1. Copying a string manually
    // --------------------------------------------------

    char source[] = "Hello";
    char destination[20];

    // Copy each character, including the terminating '\0'.
    size_t i = 0;

    while (source[i] != '\0') {
        destination[i] = source[i];
        i++;
    }

    // A C string must end with a null terminator.
    destination[i] = '\0';

    printf("Manual copy: %s\n", destination);

    // --------------------------------------------------
    // 2. Copying using strcpy()
    // --------------------------------------------------

    char original[] = "Programming";
    char copied[20];

    // strcpy copies characters until it encounters '\0',
    // including the null terminator.
    strcpy(copied, original);

    printf("strcpy copy: %s\n", copied);

    // --------------------------------------------------
    // 3. Copying into a larger destination
    // --------------------------------------------------

    char smallSource[] = "C";
    char largeDestination[50];

    // The destination has enough capacity for the source.
    strcpy(largeDestination, smallSource);

    printf("Large destination: %s\n", largeDestination);

    // --------------------------------------------------
    // 4. Copying into a destination with exact capacity
    // --------------------------------------------------

    char exactSource[] = "Hello";
    char exactDestination[6];

    // "Hello" requires 5 characters + 1 null terminator.
    strcpy(exactDestination, exactSource);

    printf("Exact capacity: %s\n", exactDestination);

    // --------------------------------------------------
    // 5. Demonstrating an unsafe copy
    // --------------------------------------------------

    char unsafeSource[] = "Long string";
    char unsafeDestination[5];

    // unsafeSource requires 12 bytes including '\0'.
    // unsafeDestination has only 5 bytes.
    //
    // This compiles, but causes a buffer overflow (UB).
    // It may corrupt memory, crash, or appear to work.
    //
    // strcpy(unsafeDestination, unsafeSource);

    // --------------------------------------------------
    // 6. Copying a limited number of characters
    // --------------------------------------------------

    char limitedSource[] = "Hello World";
    char limitedDestination[6];

    // Copy at most 5 characters.
    // strncpy does NOT guarantee null termination when
    // the source length is >= the specified limit.
    strncpy(limitedDestination, limitedSource, 5);

    // Explicitly terminate the destination.
    limitedDestination[5] = '\0';

    printf("Limited copy: %s\n", limitedDestination);

    // --------------------------------------------------
    // 7. Copying an empty string
    // --------------------------------------------------

    char emptySource[] = "";
    char emptyDestination[10];

    strcpy(emptyDestination, emptySource);

    // The copied string contains only '\0'.
    printf("Empty copy: \"%s\"\n", emptyDestination);
    printf("Empty copy length: %zu\n", strlen(emptyDestination));

    return 0;
}
