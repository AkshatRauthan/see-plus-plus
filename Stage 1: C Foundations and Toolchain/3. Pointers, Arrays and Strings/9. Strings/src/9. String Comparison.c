#include <stdio.h>
#include <string.h>

int main(void) {
    // --------------------------------------------------
    // 1. Comparing strings using strcmp()
    // --------------------------------------------------

    char first[] = "Hello";
    char second[] = "Hello";

    // strcmp compares the contents of both strings.
    int result = strcmp(first, second);

    // strcmp returns 0 when both strings are equal.
    printf("Equal strings: %d\n", result);

    // --------------------------------------------------
    // 2. Comparing different strings
    // --------------------------------------------------

    char third[] = "Hello";
    char fourth[] = "World";

    result = strcmp(third, fourth);

    // A negative result means the first string is
    // lexicographically less than the second.
    printf("Hello vs World: %d\n", result);

    // Reverse the comparison.
    result = strcmp(fourth, third);

    // A positive result means the first string is
    // lexicographically greater than the second.
    printf("World vs Hello: %d\n", result);

    // --------------------------------------------------
    // 3. Comparing strings with different lengths
    // --------------------------------------------------

    char shortString[] = "Cat";
    char longString[] = "Cats";

    result = strcmp(shortString, longString);

    // "Cat" is shorter, so '\0' is compared against 's'.
    printf("Cat vs Cats: %d\n", result);

    // --------------------------------------------------
    // 4. Comparing individual characters
    // --------------------------------------------------

    char character1 = 'A';
    char character2 = 'B';

    if (character1 == character2) {
        printf("Characters are equal\n");
    } else {
        printf("Characters are different\n");
    }

    // Characters are integer values in C.
    printf("'A' value: %d\n", character1);
    printf("'B' value: %d\n", character2);

    // --------------------------------------------------
    // 5. Why == does not compare string contents
    // --------------------------------------------------

    char stringA[] = "Hello";
    char stringB[] = "Hello";

    // Arrays decay to pointers in this expression.
    // == compares the resulting addresses, not contents.
    printf("Array addresses equal: %d\n",
           stringA == stringB);

    // Even though both arrays contain "Hello",
    // they are separate objects with distinct addresses.

    // --------------------------------------------------
    // 6. Comparing string pointers
    // --------------------------------------------------

    char *pointerA = stringA;
    char *pointerB = stringA;

    // Both pointers point to the same array.
    printf("Same address: %d\n", pointerA == pointerB);

    // Compare contents instead of pointer addresses.
    printf("Same contents: %d\n",
           strcmp(pointerA, pointerB) == 0);

    // --------------------------------------------------
    // 7. Case-sensitive comparison
    // --------------------------------------------------

    char lowercase[] = "hello";
    char uppercase[] = "Hello";

    result = strcmp(lowercase, uppercase);

    // strcmp is case-sensitive.
    printf("Case-sensitive comparison: %d\n", result);

    // --------------------------------------------------
    // 8. Manual string comparison
    // --------------------------------------------------

    char manualA[] = "Code";
    char manualB[] = "Code";

    size_t i = 0;

    // Compare characters until they differ or both reach '\0'.
    while (manualA[i] == manualB[i] &&
           manualA[i] != '\0') {
        i++;
    }

    if (manualA[i] == manualB[i]) {
        printf("Manual comparison: Equal\n");
    } else if (manualA[i] < manualB[i]) {
        printf("Manual comparison: First is smaller\n");
    } else {
        printf("Manual comparison: First is greater\n");
    }

    return 0;
}
