/**
	int const *ptr = &first;
 
	This declares a constant pointer to modifiable integer data.
	- The pointer cannot be reassigned after initialization.
	- The pointed-to integer can still be modified.
*/

#include <stdio.h>

int main(void) {
    int first = 10;
    int second = 20;

    // Constant pointer to an integer.
    // The pointer must be initialized during declaration.
    int *const ptr = &first;

    printf("Initial value: %d\n", *ptr);

    // Modifying the pointed-to value is allowed.
    *ptr = 100;

    printf("After modifying the value: %d\n", *ptr);
    printf("First variable: %d\n", first);

    // Reassigning the pointer is not allowed.
    // ptr = &second; // Compiler error: ptr is read-only.

    // The pointer still points to first.
    printf("Second variable: %d\n", second);

    return 0;
}
