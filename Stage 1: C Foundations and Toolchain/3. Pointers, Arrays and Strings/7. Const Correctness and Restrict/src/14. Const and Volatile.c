#include <stdio.h>

int main(void) {
    // A normal variable can be read and written freely.
    int normalValue = 10;

    // const prevents modification through this object.
    const int constantValue = 20;

    // volatile tells the compiler that accesses to this object
    // must respect volatile semantics.
    volatile int volatileValue = 30;

    // Both qualifiers can be applied together.
    // Read-only through C code, but each access is volatile.
    const volatile int hardwareStatus = 1;

    printf("Normal value: %d\n", normalValue);
    printf("Constant value: %d\n", constantValue);
    printf("Volatile value: %d\n", volatileValue);
    printf("Const volatile value: %d\n", hardwareStatus);

    // Normal variable can be modified.
    normalValue = 15;

    // volatile variable can be modified.
    volatileValue = 35;

    // Modifying const-qualified objects is prohibited.
    // constantValue = 25; // Compiler error.
    // hardwareStatus = 0; // Compiler error.

    printf("\nAfter modification:\n");
    printf("Normal value: %d\n", normalValue);
    printf("Volatile value: %d\n", volatileValue);

    return 0;
}
