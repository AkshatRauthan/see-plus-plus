#include <stdio.h>
#include <string.h>
#include <stddef.h>

// Manually implements strncmp().
// Compares at most n characters from two strings.
int MyStrncmp(const char *first, const char *second, size_t n) {
    while (n > 0 && *first != '\0' && *first == *second) {
        first++;
        second++;
        n--;
    }

    // If n characters matched, the strings are equal
    // within the requested comparison range.
    if (n == 0) {
        return 0;
    }

    // Convert to unsigned char before subtraction.
    // Only the sign of a nonzero result matters.
    return (int)(unsigned char)*first -
           (int)(unsigned char)*second;
}

int main(void) {
    // 1. Comparing two identical strings.
    printf("1. Identical strings: %d\n",
           strncmp("Hello", "Hello", 5));

    // 2. Comparing strings that differ at the first character.
    printf("2. Different first character: %d\n",
           strncmp("Apple", "Banana", 5));

    // 3. Differences beyond the comparison limit are ignored.
    printf("3. Difference after limit: %d\n",
           strncmp("Hello", "Help!", 3));

    // 4. Comparing the first five characters of different strings.
    printf("4. Matching prefix: %d\n",
           strncmp("Hello", "HelloWorld", 5));

    // 5. Comparing only the first two characters.
    printf("5. First two characters: %d\n",
           strncmp("Computer", "Compact", 2));

    // 6. A zero comparison limit means no characters are compared.
    printf("6. Zero comparison limit: %d\n",
           strncmp("Apple", "Banana", 0));

    // 7. Comparison stops when a null terminator is encountered.
    printf("7. Different lengths: %d\n",
           strncmp("Cat", "Catalog", 5));

    // 8. Comparing empty strings.
    printf("8. Empty strings: %d\n",
           strncmp("", "", 10));

    // 9. Case-sensitive comparison.
    printf("9. Case difference: %d\n",
           strncmp("hello", "Hello", 5));

    // 10. Comparing arrays by their contents.
    char first[] = "System";
    char second[] = "Systems";

    printf("10. Array comparison: %d\n",
           strncmp(first, second, 6));

    // 11. Comparing using a manual implementation.
    printf("11. Manual comparison: %d\n",
           MyStrncmp("Hello", "Help!", 3));

    // 12. Prefix matching example.
    const char *command = "start-server";

    if (strncmp(command, "start", 5) == 0) {
        printf("12. Command starts with 'start'\n");
    }

    // 13. Demonstrating that n limits character comparisons,
    // not the overall size or validity of either string.
    char small[] = "Hi";
    char large[] = "Hello";

    printf("13. Compare first two characters: %d\n",
           strncmp(small, large, 2));

    /*
    // DANGEROUS EXAMPLE — do not execute:

    char short_string[] = "Hi";
    char long_string[] = "Hello";

    printf("%d\n", strncmp(short_string, long_string, 10));

    // strncmp() may attempt to read beyond short_string's array
    // while looking for a difference or a null terminator.
    //
    // RESULT:
    // Undefined behavior. It might appear to work, read unrelated
    // memory, trigger AddressSanitizer, or crash.
    //
    // strncmp() limits the number of characters compared.
    // It does NOT verify that both arrays contain n accessible bytes.
    */

    return 0;
}
