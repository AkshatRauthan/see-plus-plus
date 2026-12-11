#include <stdio.h>
#include <stddef.h>

/*
 * Function pointer types with different signatures.
 */
typedef int (*IntegerFunction)(int);
typedef double (*DoubleFunction)(double);
typedef void (*VoidFunction)(void);

/*
 * Valid functions.
 */
int Square(int value) {
    return value * value;
}

int AddOne(int value) {
    return value + 1;
}

double Half(double value) {
    return value / 2.0;
}

void PrintMessage(void) {
    printf("Function executed successfully.\n");
}

/*
 * Demonstrates safe function-pointer usage.
 */
void DemonstrateValidCalls(void) {
    printf("=== 1. Valid function pointer calls ===\n");

    IntegerFunction operation = Square;

    printf("Square(5): %d\n", operation(5));

    operation = AddOne;

    printf("AddOne(5): %d\n", operation(5));

    DoubleFunction decimal_operation = Half;

    printf("Half(9.0): %.2f\n", decimal_operation(9.0));

    VoidFunction message = PrintMessage;

    message();
}

/*
 * Demonstrates checking a function pointer before calling it.
 */
void DemonstrateNullPointerCheck(void) {
    printf("\n=== 2. NULL function pointer check ===\n");

    IntegerFunction operation = NULL;

    if (operation != NULL) {
        printf("Result: %d\n", operation(10));
    } else {
        printf("Function pointer is NULL; call skipped.\n");
    }

    operation = Square;

    if (operation != NULL) {
        printf("Result after assignment: %d\n", operation(10));
    }
}

/*
 * Demonstrates a function pointer stored in a structure.
 */
typedef struct {
    IntegerFunction operation;
} Calculator;

/*
 * Safely invokes a calculator operation.
 */
int Calculate(const Calculator *calculator, int value) {
    if (calculator == NULL || calculator->operation == NULL) {
        printf("Calculator or operation is NULL.\n");
        return 0;
    }

    return calculator->operation(value);
}

void DemonstrateStructureSafety(void) {
    printf("\n=== 3. Function pointers inside structures ===\n");

    Calculator calculator = {
        .operation = Square
    };

    printf("Calculation: %d\n", Calculate(&calculator, 6));

    calculator.operation = NULL;

    printf("Calculation: %d\n", Calculate(&calculator, 6));
}

/*
 * Demonstrates that compatible function signatures matter.
 */
void DemonstrateCompatibleSignatures(void) {
    printf("\n=== 4. Compatible function signatures ===\n");

    IntegerFunction first = Square;
    IntegerFunction second = AddOne;

    printf("First: %d\n", first(4));
    printf("Second: %d\n", second(4));
}

/*
 * A function pointer should only be called while the function
 * definition remains available in the program.
 *
 * This function demonstrates ordinary pointer lifetime:
 * the function address is not associated with a local variable
 * or dynamically allocated object.
 */
void DemonstrateFunctionPointerLifetime(void) {
    printf("\n=== 5. Function pointer lifetime ===\n");

    IntegerFunction operation = Square;

    printf("Result: %d\n", operation(7));

    /*
     * The local function pointer variable ceases to exist when
     * this function returns. The function itself remains available.
     */
}

int main(void) {
    DemonstrateValidCalls();
    DemonstrateNullPointerCheck();
    DemonstrateStructureSafety();
    DemonstrateCompatibleSignatures();
    DemonstrateFunctionPointerLifetime();

    return 0;
}

/*
 * ============================================================
 * INTENTIONALLY DANGEROUS EXAMPLES
 * ============================================================
 *
 * These examples are kept outside the normal build so that the
 * main program remains safe to execute.
 *
 * Copy one example at a time into main() to investigate it.
 */

/*
 * CASE A: Calling a NULL function pointer.
 *
 * IntegerFunction operation = NULL;
 * operation(10);
 *
 * Expected:
 * - No required compile-time diagnostic.
 * - Undefined behavior at runtime.
 * - Often results in a segmentation fault.
 *
 * Clang may not diagnose this because the pointer could have
 * been assigned at runtime.
 */

/*
 * CASE B: Calling an uninitialized function pointer.
 *
 * IntegerFunction operation;
 * operation(10);
 *
 * Expected:
 * - Compiler warning may be emitted:
 *   variable 'operation' is uninitialized when used here.
 * - Undefined behavior at runtime.
 * - May crash or behave unpredictably.
 *
 * Enable warnings to help detect this mistake.
 */

/*
 * CASE C: Calling through an incompatible function pointer.
 *
 * IntegerFunction operation = (IntegerFunction)Half;
 * int result = operation(10);
 *
 * Expected:
 * - Explicit cast suppresses the incompatible-pointer warning.
 * - Calling through an incompatible function type is undefined
 *   behavior.
 * - The returned value may be meaningless.
 *
 * A cast does not make incompatible function types compatible.
 */

/*
 * CASE D: Assigning incompatible function pointers without a cast.
 *
 * IntegerFunction operation = Half;
 *
 * Expected:
 * - Clang diagnostic: incompatible function pointer types.
 * - Typically a warning, not necessarily a compilation error.
 * - If accepted as an extension or with warnings suppressed,
 *   calling through the incompatible type is undefined behavior.
 */

/*
 * CASE E: Passing the wrong number of arguments.
 *
 * IntegerFunction operation = Square;
 * operation();
 *
 * Expected:
 * - Compile-time error: too few arguments to function call.
 *
 * The compiler can detect this because the function pointer
 * has a declared prototype.
 */

/*
 * CASE F: Returning a pointer to a local function-pointer variable.
 *
 * IntegerFunction *GetOperation(void) {
 *     IntegerFunction operation = Square;
 *     return &operation;
 * }
 *
 * Expected:
 * - Compiler warning: address of stack memory associated with
 *   local variable 'operation' returned.
 * - The returned pointer becomes dangling after the function
 *   returns.
 * - Dereferencing it later causes undefined behavior.
 *
 * This is different from returning the function pointer itself.
 *
 * Correct:
 *
 * IntegerFunction GetOperation(void) {
 *     return Square;
 * }
 */
