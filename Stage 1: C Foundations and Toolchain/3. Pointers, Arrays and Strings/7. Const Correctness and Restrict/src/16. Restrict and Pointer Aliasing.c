#include <stdio.h>

// restrict promises that the modified object accessed
// through first is not conflictingly accessed through second.
static void ModifyRestricted(int *restrict first, int *restrict second) {
    *first = 10;
    *second = 20;

    printf("First: %d\n", *first);
    printf("Second: %d\n", *second);
}

int main(void) {
    int firstValue = 0;
    int secondValue = 0;

    // Separate objects: the restrict promise is satisfied.
    ModifyRestricted(&firstValue, &secondValue);

    printf("First value: %d\n", firstValue);
    printf("Second value: %d\n", secondValue);

    return 0;
}
