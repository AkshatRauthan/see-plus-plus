#include <stdio.h>
#include <stddef.h>
#include <string.h>

/*
 * ============================================================
 * 1. Function pointer declarations
 * ============================================================
 */

/* Function accepting two integers and returning an integer. */
typedef int (*BinaryOperation)(int, int);

/* Function accepting a message and returning nothing. */
typedef void (*MessageCallback)(const char *);

/*
 * ============================================================
 * 2. Basic callback implementations
 * ============================================================
 */

int Add(int left, int right) {
    return left + right;
}

int Subtract(int left, int right) {
    return left - right;
}

int Multiply(int left, int right) {
    return left * right;
}

void PrintMessage(const char *message) {
    printf("[Message] %s\n", message);
}

/*
 * ============================================================
 * 3. Function pointers as arguments
 * ============================================================
 */

/*
 * The operation is supplied by the caller.
 * Calculate does not need to know which operation it receives.
 */
int Calculate(
    int left,
    int right,
    BinaryOperation operation
) {
    if (operation == NULL) {
        return 0;
    }

    return operation(left, right);
}

/*
 * ============================================================
 * 4. Arrays of function pointers
 * ============================================================
 */

void DemonstrateFunctionPointerArray(void) {
    BinaryOperation operations[] = {
        Add,
        Subtract,
        Multiply
    };

    const char *names[] = {
        "Addition",
        "Subtraction",
        "Multiplication"
    };

    int left = 20;
    int right = 5;

    size_t count = sizeof(operations) / sizeof(operations[0]);

    printf("=== Function pointer array ===\n");

    for (size_t i = 0; i < count; i++) {
        printf(
            "%s: %d\n",
            names[i],
            operations[i](left, right)
        );
    }
}

/*
 * ============================================================
 * 5. Function pointers inside structures
 * ============================================================
 */

typedef struct {
    const char *name;
    BinaryOperation operation;
} OperationEntry;

void DemonstrateFunctionPointerStructure(void) {
    const OperationEntry operations[] = {
        {"Addition", Add},
        {"Subtraction", Subtract},
        {"Multiplication", Multiply}
    };

    size_t count = sizeof(operations) / sizeof(operations[0]);

    printf("\n=== Function pointers in structures ===\n");

    for (size_t i = 0; i < count; i++) {
        printf(
            "%s: %d\n",
            operations[i].name,
            operations[i].operation(12, 4)
        );
    }
}

/*
 * ============================================================
 * 6. Callback state using context pointers
 * ============================================================
 */

typedef struct {
    int invocation_count;
    int total;
} CallbackState;

/*
 * A stateful callback updates the context object.
 */
void StatefulCallback(int value, void *context) {
    CallbackState *state = context;

    if (state == NULL) {
        return;
    }

    state->invocation_count++;
    state->total += value;
}

typedef void (*StatefulFunction)(int, void *);

void DemonstrateCallbackState(void) {
    CallbackState state = {
        .invocation_count = 0,
        .total = 0
    };

    StatefulFunction callback = StatefulCallback;

    printf("\n=== Callback state ===\n");

    callback(10, &state);
    callback(20, &state);
    callback(30, &state);

    printf("Invocations: %d\n", state.invocation_count);
    printf("Total: %d\n", state.total);
}

/*
 * ============================================================
 * 7. Generic callbacks
 * ============================================================
 */

typedef void (*GenericCallback)(void *data, void *context);

typedef struct {
    int value;
} Number;

typedef struct {
    const char *value;
} Text;

void PrintNumber(void *data, void *context) {
    (void)context;

    const Number *number = data;

    if (number == NULL) {
        return;
    }

    printf("Number: %d\n", number->value);
}

void PrintText(void *data, void *context) {
    (void)context;

    const Text *text = data;

    if (text == NULL || text->value == NULL) {
        return;
    }

    printf("Text: %s\n", text->value);
}

void DemonstrateGenericCallbacks(void) {
    Number number = {
        .value = 42
    };

    Text text = {
        .value = "Function pointers in C"
    };

    GenericCallback number_callback = PrintNumber;
    GenericCallback text_callback = PrintText;

    printf("\n=== Generic callbacks ===\n");

    number_callback(&number, NULL);
    text_callback(&text, NULL);
}

/*
 * ============================================================
 * 8. Callback registration and execution
 * ============================================================
 */

#define MAX_CALLBACKS 4

typedef struct {
    const char *name;
    MessageCallback function;
} RegisteredCallback;

typedef struct {
    RegisteredCallback entries[MAX_CALLBACKS];
    size_t count;
} CallbackManager;

void CallbackManagerInitialize(CallbackManager *manager) {
    if (manager == NULL) {
        return;
    }

    manager->count = 0;
}

int RegisterMessageCallback(
    CallbackManager *manager,
    const char *name,
    MessageCallback function
) {
    if (manager == NULL || name == NULL || function == NULL) {
        return 0;
    }

    if (manager->count >= MAX_CALLBACKS) {
        return 0;
    }

    for (size_t i = 0; i < manager->count; i++) {
        if (strcmp(manager->entries[i].name, name) == 0) {
            return 0;
        }
    }

    manager->entries[manager->count] = (RegisteredCallback) {
        .name = name,
        .function = function
    };

    manager->count++;

    return 1;
}

void ExecuteMessageCallbacks(
    const CallbackManager *manager,
    const char *message
) {
    if (manager == NULL || message == NULL) {
        return;
    }

    for (size_t i = 0; i < manager->count; i++) {
        manager->entries[i].function(message);
    }
}

void DemonstrateCallbackRegistration(void) {
    CallbackManager manager;

    CallbackManagerInitialize(&manager);

    RegisterMessageCallback(&manager, "primary", PrintMessage);

    printf("\n=== Callback registration ===\n");

    ExecuteMessageCallbacks(&manager, "Callbacks executed successfully.");
}

/*
 * ============================================================
 * 9. Returning function pointers
 * ============================================================
 */

BinaryOperation GetOperation(char symbol) {
    switch (symbol) {
        case '+':
            return Add;

        case '-':
            return Subtract;

        case '*':
            return Multiply;

        default:
            return NULL;
    }
}

void DemonstrateReturningFunctionPointers(void) {
    BinaryOperation operation = GetOperation('+');

    printf("\n=== Returning function pointers ===\n");

    if (operation != NULL) {
        printf("Result: %d\n", operation(15, 5));
    } else {
        printf("Unknown operation.\n");
    }
}

/*
 * ============================================================
 * 10. Main
 * ============================================================
 */

int main(void) {
    printf("=== Function pointers and callbacks ===\n\n");

    /*
     * Direct callback invocation.
     */
    MessageCallback message = PrintMessage;
    message("Direct callback invocation.");

    /*
     * Passing a callback as an argument.
     */
    printf("\n=== Callback as an argument ===\n");
    printf("Addition: %d\n", Calculate(10, 5, Add));
    printf("Multiplication: %d\n", Calculate(10, 5, Multiply));

    DemonstrateFunctionPointerArray();
    DemonstrateFunctionPointerStructure();
    DemonstrateCallbackState();
    DemonstrateGenericCallbacks();
    DemonstrateCallbackRegistration();
    DemonstrateReturningFunctionPointers();

    return 0;
}
