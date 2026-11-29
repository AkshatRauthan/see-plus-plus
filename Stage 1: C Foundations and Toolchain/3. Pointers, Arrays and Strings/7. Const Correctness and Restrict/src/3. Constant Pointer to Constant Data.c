/**
	const int *const ptr = &variable;
 
	This declares a constant pointer to constant unmodifiable integer data.
	- The pointer cannot be reassigned.
	- The pointed-to value cannot be modified through the pointer.
*/

#include <stdio.h>

int main(void) {
    int first = 10;
    int second = 20;

    // Constant pointer to constant integer data.
    // Neither the pointer nor the value can be modified through ptr.
    const int *const ptr = &first;

    printf("Initial value: %d\n", *ptr);
    printf("First variable: %d\n", first);

    // Modifying the pointed-to value through ptr is not allowed.
    // *ptr = 100; // Compiler error: pointed-to data is read-only.

    // Reassigning the pointer is also not allowed.
    // ptr = &second; // Compiler error: pointer is read-only.

    // The original variable is not itself const.
    // It can be modified directly.
    first = 50;

    printf("\nAfter modifying first directly:\n");
    printf("Value through ptr: %d\n", *ptr);
    printf("First variable: %d\n", first);

    printf("\nSecond variable: %d\n", second);

    return 0;
}
