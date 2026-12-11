#include <stdio.h>
#include <stddef.h>
#include <string.h>

/*
 * Generic binary operation callback.
 *
 * The callback receives two operands, an output pointer,
 * and an optional context pointer.
 *
 * Returns:
 * 1 on success
 * 0 on failure
 */
typedef int (*BinaryOperation)(
    double left,
    double right,
    double *result,
    void *context
);

/*
 * Represents one calculator operation.
 */
typedef struct {
    char symbol;
    const char *name;
    BinaryOperation function;
    void *context;
} Operation;

/*
 * Calculator stores a collection of registered operations.
 */
#define MAX_OPERATIONS 16

typedef struct {
    Operation operations[MAX_OPERATIONS];
    size_t count;
} Calculator;

/*
 * Initializes the calculator.
 */
void CalculatorInitialize(Calculator *calculator) {
    if (calculator == NULL) {
        return;
    }

    calculator->count = 0;
}

/*
 * Registers a new operation.
 */
int RegisterOperation(
    Calculator *calculator,
    char symbol,
    const char *name,
    BinaryOperation function,
    void *context
) {
    if (calculator == NULL || name == NULL || function == NULL) {
        return 0;
    }

    if (calculator->count >= MAX_OPERATIONS) {
        return 0;
    }

    /*
     * Prevent duplicate operation symbols.
     */
    for (size_t i = 0; i < calculator->count; i++) {
        if (calculator->operations[i].symbol == symbol) {
            return 0;
        }
    }

    calculator->operations[calculator->count] = (Operation) {
        .symbol = symbol,
        .name = name,
        .function = function,
        .context = context
    };

    calculator->count++;

    return 1;
}

/*
 * Finds an operation by its symbol.
 */
const Operation *FindOperation(
    const Calculator *calculator,
    char symbol
) {
    if (calculator == NULL) {
        return NULL;
    }

    for (size_t i = 0; i < calculator->count; i++) {
        if (calculator->operations[i].symbol == symbol) {
            return &calculator->operations[i];
        }
    }

    return NULL;
}

/*
 * Executes a registered operation.
 */
int Calculate(
    const Calculator *calculator,
    char symbol,
    double left,
    double right,
    double *result
) {
    if (calculator == NULL || result == NULL) {
        return 0;
    }

    const Operation *operation = FindOperation(calculator, symbol);

    if (operation == NULL) {
        printf("Error: Unknown operator '%c'.\n", symbol);
        return 0;
    }

    if (!operation->function(
            left,
            right,
            result,
            operation->context
        )) {
        printf("Error: Operation '%s' failed.\n", operation->name);
        return 0;
    }

    return 1;
}

/*
 * Addition callback.
 */
int Add(
    double left,
    double right,
    double *result,
    void *context
) {
    (void)context;

    if (result == NULL) {
        return 0;
    }

    *result = left + right;

    return 1;
}

/*
 * Subtraction callback.
 */
int Subtract(
    double left,
    double right,
    double *result,
    void *context
) {
    (void)context;

    if (result == NULL) {
        return 0;
    }

    *result = left - right;

    return 1;
}

/*
 * Multiplication callback.
 */
int Multiply(
    double left,
    double right,
    double *result,
    void *context
) {
    (void)context;

    if (result == NULL) {
        return 0;
    }

    *result = left * right;

    return 1;
}

/*
 * Division callback.
 */
int Divide(
    double left,
    double right,
    double *result,
    void *context
) {
    (void)context;

    if (result == NULL) {
        return 0;
    }

    if (right == 0.0) {
        return 0;
    }

    *result = left / right;

    return 1;
}

/*
 * Context for percentage calculations.
 *
 * The percentage operation calculates:
 *
 * left * right / 100
 */
typedef struct {
    double divisor;
} PercentageContext;

int Percentage(
    double left,
    double right,
    double *result,
    void *context
) {
    const PercentageContext *state = context;

    if (result == NULL || state == NULL || state->divisor == 0.0) {
        return 0;
    }

    *result = left * right / state->divisor;

    return 1;
}

/*
 * Displays all registered operations.
 */
void ListOperations(const Calculator *calculator) {
    if (calculator == NULL) {
        return;
    }

    printf("Available operations:\n");

    for (size_t i = 0; i < calculator->count; i++) {
        printf(
            "  %c : %s\n",
            calculator->operations[i].symbol,
            calculator->operations[i].name
        );
    }
}

/*
 * Executes a calculation and prints its result.
 */
void RunCalculation(
    const Calculator *calculator,
    double left,
    char symbol,
    double right
) {
    double result = 0.0;

    if (Calculate(calculator, symbol, left, right, &result)) {
        printf(
            "%.2f %c %.2f = %.2f\n",
            left,
            symbol,
            right,
            result
        );
    }
}

int main(void) {
    Calculator calculator;

    CalculatorInitialize(&calculator);

    /*
     * Register the standard arithmetic operations.
     */
    RegisterOperation(&calculator, '+', "Addition", Add, NULL);
    RegisterOperation(&calculator, '-', "Subtraction", Subtract, NULL);
    RegisterOperation(&calculator, '*', "Multiplication", Multiply, NULL);
    RegisterOperation(&calculator, '/', "Division", Divide, NULL);

    /*
     * Register a custom operation with its own context.
     */
    PercentageContext percentage_context = {
        .divisor = 100.0
    };

    RegisterOperation(
        &calculator,
        '%',
        "Percentage",
        Percentage,
        &percentage_context
    );

    printf("=== Callback-based calculator ===\n\n");

    ListOperations(&calculator);

    printf("\n=== Calculations ===\n");

    RunCalculation(&calculator, 20.0, '+', 10.0);
    RunCalculation(&calculator, 20.0, '-', 10.0);
    RunCalculation(&calculator, 20.0, '*', 10.0);
    RunCalculation(&calculator, 20.0, '/', 10.0);
    RunCalculation(&calculator, 200.0, '%', 15.0);

    printf("\n=== Error handling ===\n");

    RunCalculation(&calculator, 20.0, '/', 0.0);
    RunCalculation(&calculator, 20.0, '^', 2.0);

    /*
     * Attempt to register an operation using an existing symbol.
     */
    printf(
        "\nDuplicate registration: %s\n",
        RegisterOperation(
            &calculator,
            '+',
            "Another addition",
            Add,
            NULL
        ) ? "Success" : "Failed"
    );

    return 0;
}
