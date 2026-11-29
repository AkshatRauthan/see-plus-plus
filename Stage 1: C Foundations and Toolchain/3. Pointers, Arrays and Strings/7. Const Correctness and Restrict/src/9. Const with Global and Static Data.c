#include <stdio.h>

// Global constant: readable throughout this file.
// Its value cannot be modified.
const int GlobalLimit = 100;

// File-scope static constant.
// This name is restricted to this source file.
static const int InternalLimit = 50;

// Demonstrates a local static constant.
static void PrintLocalConstant(void) {
    // Retains static storage duration but is read-only.
    static const int LocalLimit = 25;

    printf("Local static constant: %d\n", LocalLimit);
}

int main(void) {
    printf("Global constant: %d\n", GlobalLimit);
    printf("File-scope static constant: %d\n", InternalLimit);

    PrintLocalConstant();
    PrintLocalConstant();

    // Modifying const objects is prohibited.
    // GlobalLimit = 200;    // Compiler error.
    // InternalLimit = 100;  // Compiler error.

    return 0;
}
