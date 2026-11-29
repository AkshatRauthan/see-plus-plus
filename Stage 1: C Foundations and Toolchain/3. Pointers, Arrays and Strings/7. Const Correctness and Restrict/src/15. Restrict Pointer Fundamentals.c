#include <stdio.h>

// The restricted pointer is the primary access path
// to the object modified during this function execution.
static void ModifyValue(int *restrict ptr) {
    // Modification through the restricted pointer is allowed.
    *ptr = 100;

    printf("Value through restrict pointer: %d\n", *ptr);
}

int main(void) {
    int value = 10;

    // A restricted pointer to value.
    int *restrict ptr = &value;

    printf("Initial value: %d\n", value);

    // Modifying the object through the restricted pointer is allowed.
    *ptr = 50;

    printf("After modification through ptr: %d\n", value);

    // Pass the restricted pointer to a function.
    ModifyValue(ptr);

    printf("After function call: %d\n", value);

    return 0;
}
