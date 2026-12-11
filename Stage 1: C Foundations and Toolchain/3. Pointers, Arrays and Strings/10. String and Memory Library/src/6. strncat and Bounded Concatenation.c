#include <stdio.h>
#include <string.h>

int main(void) {
    // --------------------------------------------------
    // 1. Basic strncat()
    // --------------------------------------------------

    char destination[30] = "Hello";
    char source[] = " World";

    // Append at most six characters from source.
    strncat(destination, source, 6);

    printf("Concatenated: %s\n", destination);

    // --------------------------------------------------
    // 2. Append only part of the source
    // --------------------------------------------------

    char message[30] = "C";
    char language[] = " Programming";

    // Append only the first four characters.
    strncat(message, language, 4);

    printf("Partial append: %s\n", message);

    // --------------------------------------------------
    // 3. Append the complete source
    // --------------------------------------------------

    char first[30] = "Good";
    char second[] = " Morning";

    strncat(first, second, strlen(second));

    printf("Complete append: %s\n", first);

    // --------------------------------------------------
    // 4. Append zero characters
    // --------------------------------------------------

    char unchanged[20] = "Hello";

    // Appending zero characters leaves the string unchanged.
    strncat(unchanged, " World", 0);

    printf("Zero append: %s\n", unchanged);

    // --------------------------------------------------
    // 5. Append an empty source
    // --------------------------------------------------

    char greeting[20] = "Hello";

    strncat(greeting, "", 5);

    printf("Empty source: %s\n", greeting);

    // --------------------------------------------------
    // 6. Destination capacity calculation
    // --------------------------------------------------

    char buffer[20] = "Hello";
    const char *addition = " Programming";

    size_t currentLength = strlen(buffer);
    size_t remainingCapacity = sizeof buffer - currentLength - 1;
    size_t sourceLength = strlen(addition);

    // Append only as many characters as can fit.
    size_t appendLength = sourceLength;

    if (appendLength > remainingCapacity) {
        appendLength = remainingCapacity;
    }

    strncat(buffer, addition, appendLength);

    printf("Bounded append: %s\n", buffer);
    printf("Appended characters: %zu\n", appendLength);
    printf("Remaining capacity: %zu\n",
           sizeof buffer - strlen(buffer) - 1);

    // --------------------------------------------------
    // 7. Exact destination capacity
    // --------------------------------------------------

    char exact[10] = "Cat";

    // Existing length = 3.
    // Available space for appended characters = 6.
    // This includes space for the final null terminator.
    strncat(exact, "123456789", 6);

    printf("Exact capacity: %s\n", exact);

    // --------------------------------------------------
    // 8. Source limit is not destination capacity
    // --------------------------------------------------

    char small[8] = "Hello";

    // n = 3 means append three source characters.
    // But destination needs:
    // 5 existing + 3 appended + 1 terminator = 9 bytes.
    //
    // Available capacity is only 8 bytes.
    //
    // Expected outcome:
    // Undefined behavior due to writing beyond small.
    // It may corrupt memory, appear to work, or crash.
    // ASan will commonly report stack-buffer-overflow.
    //
    // Uncomment only when testing with sanitizers:
    //
    // strncat(small, " World", 3);

    return 0;
}
