#include <stdio.h>
#include <string.h>

// --------------------------------------------------
// 1. Manual implementation of strcmp()
// --------------------------------------------------

int MyStrcmp(const char *first, const char *second) {
    // Continue while corresponding characters match
    // and neither string has reached its terminator.
    while (*first != '\0' && *first == *second) {
        first++;
        second++;
    }

    // Return the difference between the first
    // pair of unsigned character values that differ.
    return (int)(unsigned char)*first -
           (int)(unsigned char)*second;
}

int main(void) {
    // --------------------------------------------------
    // 2. Comparing identical strings
    // --------------------------------------------------

    char first[] = "Apple";
    char second[] = "Apple";

    int result = strcmp(first, second);

    printf("Identical strings: %d\n", result);

    if (result == 0) {
        printf("The strings are equal\n");
    }

    // --------------------------------------------------
    // 3. Comparing different strings
    // --------------------------------------------------

    char a[] = "Apple";
    char b[] = "Banana";

    result = strcmp(a, b);

    printf("Apple vs Banana: %d\n", result);

    if (result < 0) {
        printf("Apple comes before Banana\n");
    }

    // --------------------------------------------------
    // 4. Reverse comparison
    // --------------------------------------------------

    result = strcmp(b, a);

    printf("Banana vs Apple: %d\n", result);

    if (result > 0) {
        printf("Banana comes after Apple\n");
    }

    // --------------------------------------------------
    // 5. Comparing different lengths
    // --------------------------------------------------

    char shortString[] = "Cat";
    char longString[] = "Cats";

    result = strcmp(shortString, longString);

    printf("Cat vs Cats: %d\n", result);

    // The null terminator of "Cat" is compared against
    // the 's' character in "Cats".

    // --------------------------------------------------
    // 6. Case sensitivity
    // --------------------------------------------------

    char lowercase[] = "apple";
    char uppercase[] = "Apple";

    result = strcmp(lowercase, uppercase);

    printf("apple vs Apple: %d\n", result);

    // strcmp() is case-sensitive.
    // Character ordering follows the execution
    // character set, commonly ASCII.

    // --------------------------------------------------
    // 7. Comparing empty strings
    // --------------------------------------------------

    char empty1[] = "";
    char empty2[] = "";

    printf("Empty vs empty: %d\n",
           strcmp(empty1, empty2));

    // --------------------------------------------------
    // 8. Manual comparison
    // --------------------------------------------------

    char manualA[] = "Hello";
    char manualB[] = "Hello";

    printf("MyStrcmp result: %d\n",
           MyStrcmp(manualA, manualB));

    // --------------------------------------------------
    // 9. Comparing array contents versus addresses
    // --------------------------------------------------

    char array1[] = "Hello";
    char array2[] = "Hello";

    // Arrays cannot be compared using == in C.
    // In this expression, both arrays decay into
    // pointers to their first elements.
    //
    // This compares their addresses, not their contents.
    printf("Array addresses equal: %s\n",
           array1 == array2 ? "Yes" : "No");

    printf("Array contents equal: %s\n",
           strcmp(array1, array2) == 0 ? "Yes" : "No");

    // --------------------------------------------------
    // 10. Comparing pointers to the same string
    // --------------------------------------------------

    const char *pointer1 = "Programming";
    const char *pointer2 = pointer1;

    printf("Same pointer address: %s\n",
           pointer1 == pointer2 ? "Yes" : "No");

    printf("Same string contents: %s\n",
           strcmp(pointer1, pointer2) == 0 ? "Yes" : "No");

    return 0;
}
