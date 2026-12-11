#include <stdio.h>
#include <stddef.h>
#include <string.h>

#define MAX_CALLBACKS 8

/*
 * Callback function signature.
 *
 * Each callback receives a message and its own context pointer.
 */
typedef void (*Callback)(const char *message, void *context);

/*
 * Represents one registered callback.
 *
 * Each registration has:
 * - A unique name.
 * - A callback function.
 * - A context pointer.
 */
typedef struct {
    char name[32];
    Callback function;
    void *context;
} CallbackEntry;

/*
 * Callback manager.
 */
typedef struct {
    CallbackEntry entries[MAX_CALLBACKS];
    size_t count;
} CallbackManager;

/*
 * Initializes the callback manager.
 */
void CallbackManagerInitialize(CallbackManager *manager) {
    if (manager == NULL) {
        return;
    }

    manager->count = 0;
}

/*
 * Searches for a callback by name.
 *
 * Returns its index or -1 when not found.
 */
int FindCallback(const CallbackManager *manager, const char *name) {
    if (manager == NULL || name == NULL) {
        return -1;
    }

    for (size_t i = 0; i < manager->count; i++) {
        if (strcmp(manager->entries[i].name, name) == 0) {
            return (int)i;
        }
    }

    return -1;
}

/*
 * Registers a callback.
 *
 * Returns:
 *  1 on success
 *  0 on failure
 */
int RegisterCallback(
    CallbackManager *manager,
    const char *name,
    Callback function,
    void *context
) {
    if (manager == NULL || name == NULL || function == NULL) {
        return 0;
    }

    if (name[0] == '\0') {
        return 0;
    }

    /*
     * Prevent duplicate callback names.
     */
    if (FindCallback(manager, name) >= 0) {
        return 0;
    }

    if (manager->count >= MAX_CALLBACKS) {
        return 0;
    }

    /*
     * Ensure the callback name fits inside the fixed-size array.
     */
    size_t name_length = strlen(name);

    if (name_length >= sizeof(manager->entries[0].name)) {
        return 0;
    }

    CallbackEntry *entry = &manager->entries[manager->count];

    /*
     * Copy the name including its terminating null character.
     */
    memcpy(entry->name, name, name_length + 1);

    entry->function = function;
    entry->context = context;

    manager->count++;

    return 1;
}

/*
 * Removes a callback by name.
 *
 * Remaining entries are shifted to preserve a compact array.
 */
int UnregisterCallback(CallbackManager *manager, const char *name) {
    if (manager == NULL || name == NULL) {
        return 0;
    }

    int index = FindCallback(manager, name);

    if (index < 0) {
        return 0;
    }

    size_t position = (size_t)index;

    /*
     * Shift all subsequent entries one position to the left.
     */
    for (size_t i = position; i + 1 < manager->count; i++) {
        manager->entries[i] = manager->entries[i + 1];
    }

    manager->count--;

    /*
     * Clear the now-unused final slot.
     */
    manager->entries[manager->count] = (CallbackEntry){0};

    return 1;
}

/*
 * Executes every registered callback.
 */
void ExecuteCallbacks(
    const CallbackManager *manager,
    const char *message
) {
    if (manager == NULL || message == NULL) {
        return;
    }

    for (size_t i = 0; i < manager->count; i++) {
        const CallbackEntry *entry = &manager->entries[i];

        entry->function(message, entry->context);
    }
}

/*
 * Displays all registered callback names.
 */
void ListCallbacks(const CallbackManager *manager) {
    if (manager == NULL) {
        return;
    }

    printf("Registered callbacks (%zu):\n", manager->count);

    for (size_t i = 0; i < manager->count; i++) {
        printf("  %zu. %s\n", i + 1, manager->entries[i].name);
    }
}

/*
 * Context for a logging callback.
 */
typedef struct {
    const char *prefix;
    int messages_received;
} LoggerState;

/*
 * Prints messages using a configurable prefix.
 */
void LoggerCallback(const char *message, void *context) {
    LoggerState *state = context;

    if (message == NULL || state == NULL) {
        return;
    }

    state->messages_received++;

    printf(
        "[%s] %s\n",
        state->prefix,
        message
    );
}

/*
 * Context for a message counter.
 */
typedef struct {
    int count;
} CounterState;

/*
 * Counts how many messages were received.
 */
void CounterCallback(const char *message, void *context) {
    CounterState *state = context;

    if (message == NULL || state == NULL) {
        return;
    }

    state->count++;
}

/*
 * Callback without state.
 */
void ConsoleCallback(const char *message, void *context) {
    (void)context;

    if (message == NULL) {
        return;
    }

    printf("[Console] %s\n", message);
}

int main(void) {
    CallbackManager manager;

    CallbackManagerInitialize(&manager);

    LoggerState logger = {
        .prefix = "Logger",
        .messages_received = 0
    };

    CounterState counter = {
        .count = 0
    };

    printf("=== Callback registration ===\n");

    printf(
        "Register logger: %s\n",
        RegisterCallback(
            &manager,
            "logger",
            LoggerCallback,
            &logger
        ) ? "Success" : "Failed"
    );

    printf(
        "Register counter: %s\n",
        RegisterCallback(
            &manager,
            "counter",
            CounterCallback,
            &counter
        ) ? "Success" : "Failed"
    );

    printf(
        "Register console: %s\n",
        RegisterCallback(
            &manager,
            "console",
            ConsoleCallback,
            NULL
        ) ? "Success" : "Failed"
    );

    /*
     * Attempt to register a duplicate name.
     */
    printf(
        "Register duplicate logger: %s\n",
        RegisterCallback(
            &manager,
            "logger",
            ConsoleCallback,
            NULL
        ) ? "Success" : "Failed"
    );

    printf("\n=== Current registrations ===\n");
    ListCallbacks(&manager);

    /*
     * Execute all registered callbacks.
     */
    printf("\n=== First execution ===\n");
    ExecuteCallbacks(&manager, "Application started.");

    printf("\n=== Unregister callback ===\n");

    printf(
        "Remove console: %s\n",
        UnregisterCallback(&manager, "console")
            ? "Success"
            : "Failed"
    );

    printf(
        "Remove unknown: %s\n",
        UnregisterCallback(&manager, "unknown")
            ? "Success"
            : "Failed"
    );

    ListCallbacks(&manager);

    /*
     * Execute the remaining callbacks.
     */
    printf("\n=== Second execution ===\n");
    ExecuteCallbacks(&manager, "Application running.");

    printf("\n=== Final callback state ===\n");
    printf("Logger messages: %d\n", logger.messages_received);
    printf("Counter messages: %d\n", counter.count);

    return 0;
}
