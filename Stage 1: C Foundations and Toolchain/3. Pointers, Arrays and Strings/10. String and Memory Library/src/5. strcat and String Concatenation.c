#include <stdio.h>
#include <string.h>

// --------------------------------------------------
// 1. Manual implementation of strcat()
// --------------------------------------------------

char *MyStrcat(char *destination, const char *source) {
    char *start = destination;

    // Find the destination's existing null terminator.
    while (*destination != '\0') {
        destination++;
    }

    // Copy the source, including its null terminator.
    while ((*destination++ = *source++) != '\0') {
        // Copy happens in the loop condition.
    }

    return start;
}

int main(void) {
    // --------------------------------------------------
    // 2. Basic strcat()
    // --------------------------------------------------

    char first[30] = "Hello";
    char second[] = " World";

    // Append second to first.
    strcat(first, second);

    printf("Concatenated: %s\n", first);

    // --------------------------------------------------
    // 3. Multiple concatenations
    // --------------------------------------------------

    char message[50] = "C";

    strcat(message, " Programming");
    strcat(message, " Language");

    printf("Message: %s\n", message);

    // --------------------------------------------------
    // 4. Concatenating with an empty string
    // --------------------------------------------------

    char greeting[20] = "Hello";
    char empty[] = "";

    // Appending an empty string does not change greeting.
    strcat(greeting, empty);

    printf("After empty append: %s\n", greeting);

    // --------------------------------------------------
    // 5. Concatenating onto an empty destination
    // --------------------------------------------------

    char destination[20] = "";
    char source[] = "Programming";

    strcat(destination, source);

    printf("Empty destination: %s\n", destination);

    // --------------------------------------------------
    // 6. Manual concatenation
    // --------------------------------------------------

    char manual[30] = "Learning";

    MyStrcat(manual, " C");

    printf("Manual concatenation: %s\n", manual);

    // --------------------------------------------------
    // 7. Concatenation with a separator
    // --------------------------------------------------

    char fullName[40] = "John";
    char lastName[] = "Doe";

    strcat(fullName, " ");
    strcat(fullName, lastName);

    printf("Full name: %s\n", fullName);

    // --------------------------------------------------
    // 8. Concatenation and destination capacity
    // --------------------------------------------------

    char buffer[20] = "Hello";
    const char *addition = " Programming";

    size_t currentLength = strlen(buffer);
    size_t additionLength = strlen(addition);
    size_t required = currentLength + additionLength + 1;

    printf("Current length: %zu\n", currentLength);
    printf("Additional length: %zu\n", additionLength);
    printf("Required capacity: %zu\n", required);
    printf("Available capacity: %zu\n", sizeof buffer);

    if (required <= sizeof buffer) {
        strcat(buffer, addition);
        printf("Safe append: %s\n", buffer);
    } else {
        printf("Insufficient capacity\n");
    }

    // --------------------------------------------------
    // 9. Insufficient destination capacity
    // --------------------------------------------------

    char small[8] = "Hello";

    // "Hello" occupies six bytes including '\0'.
    // Appending " World" requires seven more bytes.
    //
    // Total required: 13 bytes.
    // Available: 8 bytes.
    //
    // Expected outcome:
    // Undefined behavior due to writing beyond small.
    // It may corrupt nearby memory, appear to work,
    // or crash. ASan will commonly report a
    // stack-buffer-overflow.
    //
    // Uncomment only when testing with sanitizers:
    //
    // strcat(small, " World");

    return 0;
}
