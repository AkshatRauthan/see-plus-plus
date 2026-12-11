#include <stdio.h>
#include <stddef.h>

/*
 * Events supported by the application.
 */
typedef enum {
    EVENT_BUTTON_CLICKED,
    EVENT_KEY_PRESSED,
    EVENT_MOUSE_MOVED,
    EVENT_APPLICATION_EXIT
} EventType;

/*
 * Event information passed to handlers.
 */
typedef struct {
    EventType type;
    int x;
    int y;
    int key;
} Event;

/*
 * Every event handler follows this function signature.
 */
typedef void (*EventHandler)(const Event *event, void *context);

/*
 * A registered handler stores:
 * - The event type it handles.
 * - Its callback function.
 * - Its private context pointer.
 */
typedef struct {
    EventType type;
    EventHandler handler;
    void *context;
} EventRegistration;

/*
 * Simple event system.
 *
 * The fixed-size array keeps this example focused on callback
 * dispatch rather than dynamic memory management.
 */
#define MAX_HANDLERS 16

typedef struct {
    EventRegistration registrations[MAX_HANDLERS];
    size_t count;
} EventSystem;

/*
 * Initializes an event system.
 */
void EventSystemInitialize(EventSystem *system) {
    if (system == NULL) {
        return;
    }

    system->count = 0;
}

/*
 * Registers a handler for a particular event type.
 *
 * Returns:
 *  1 on success
 *  0 on failure
 */
int RegisterEventHandler(
    EventSystem *system,
    EventType type,
    EventHandler handler,
    void *context
) {
    if (system == NULL || handler == NULL) {
        return 0;
    }

    if (system->count >= MAX_HANDLERS) {
        return 0;
    }

    system->registrations[system->count] = (EventRegistration) {
        .type = type,
        .handler = handler,
        .context = context
    };

    system->count++;

    return 1;
}

/*
 * Dispatches an event to every matching registered handler.
 */
void DispatchEvent(EventSystem *system, const Event *event) {
    if (system == NULL || event == NULL) {
        return;
    }

    for (size_t i = 0; i < system->count; i++) {
        EventRegistration *registration = &system->registrations[i];

        if (registration->type == event->type) {
            registration->handler(event, registration->context);
        }
    }
}

/*
 * Context for tracking button clicks.
 */
typedef struct {
    int click_count;
    const char *button_name;
} ButtonState;

/*
 * Handles button click events.
 */
void HandleButtonClick(const Event *event, void *context) {
    ButtonState *state = context;

    if (event == NULL || state == NULL) {
        return;
    }

    state->click_count++;

    printf(
        "[Button] %s clicked at (%d, %d). Total clicks: %d\n",
        state->button_name,
        event->x,
        event->y,
        state->click_count
    );
}

/*
 * Context for tracking keyboard input.
 */
typedef struct {
    int key_count;
} KeyboardState;

/*
 * Handles keyboard events.
 */
void HandleKeyPress(const Event *event, void *context) {
    KeyboardState *state = context;

    if (event == NULL || state == NULL) {
        return;
    }

    state->key_count++;

    printf(
        "[Keyboard] Key '%c' pressed. Total keys: %d\n",
        event->key,
        state->key_count
    );
}

/*
 * Handles mouse movement events.
 */
void HandleMouseMovement(const Event *event, void *context) {
    (void)context;

    if (event == NULL) {
        return;
    }

    printf("[Mouse] Cursor moved to (%d, %d)\n", event->x, event->y);
}

/*
 * Handles application shutdown.
 */
void HandleApplicationExit(const Event *event, void *context) {
    (void)event;

    const char *message = context;

    if (message == NULL) {
        return;
    }

    printf("[Application] %s\n", message);
}

/*
 * Converts an event type to a readable string.
 */
const char *EventTypeName(EventType type) {
    switch (type) {
        case EVENT_BUTTON_CLICKED:
            return "BUTTON_CLICKED";

        case EVENT_KEY_PRESSED:
            return "KEY_PRESSED";

        case EVENT_MOUSE_MOVED:
            return "MOUSE_MOVED";

        case EVENT_APPLICATION_EXIT:
            return "APPLICATION_EXIT";

        default:
            return "UNKNOWN";
    }
}

/*
 * Prints a generic event description.
 */
void LogEvent(const Event *event, void *context) {
    (void)context;

    if (event == NULL) {
        return;
    }

    printf("[Logger] Event received: %s\n", EventTypeName(event->type));
}

int main(void) {
    EventSystem system;

    EventSystemInitialize(&system);

    ButtonState button_state = {
        .click_count = 0,
        .button_name = "Submit"
    };

    KeyboardState keyboard_state = {
        .key_count = 0
    };

    /*
     * Register application event handlers.
     */
    RegisterEventHandler(
        &system,
        EVENT_BUTTON_CLICKED,
        HandleButtonClick,
        &button_state
    );

    RegisterEventHandler(
        &system,
        EVENT_KEY_PRESSED,
        HandleKeyPress,
        &keyboard_state
    );

    RegisterEventHandler(
        &system,
        EVENT_MOUSE_MOVED,
        HandleMouseMovement,
        NULL
    );

    RegisterEventHandler(
        &system,
        EVENT_APPLICATION_EXIT,
        HandleApplicationExit,
        "Shutting down."
    );

    /*
     * Register a logger for every event type.
     *
     * The same callback can be registered for multiple event types.
     */
    RegisterEventHandler(
        &system,
        EVENT_BUTTON_CLICKED,
        LogEvent,
        NULL
    );

    RegisterEventHandler(
        &system,
        EVENT_KEY_PRESSED,
        LogEvent,
        NULL
    );

    RegisterEventHandler(
        &system,
        EVENT_MOUSE_MOVED,
        LogEvent,
        NULL
    );

    RegisterEventHandler(
        &system,
        EVENT_APPLICATION_EXIT,
        LogEvent,
        NULL
    );

    printf("=== Event-driven application ===\n\n");

    /*
     * Simulate application events.
     */
    const Event events[] = {
        {
            .type = EVENT_BUTTON_CLICKED,
            .x = 120,
            .y = 80,
            .key = 0
        },
        {
            .type = EVENT_KEY_PRESSED,
            .x = 0,
            .y = 0,
            .key = 'A'
        },
        {
            .type = EVENT_MOUSE_MOVED,
            .x = 250,
            .y = 140,
            .key = 0
        },
        {
            .type = EVENT_BUTTON_CLICKED,
            .x = 150,
            .y = 90,
            .key = 0
        },
        {
            .type = EVENT_APPLICATION_EXIT,
            .x = 0,
            .y = 0,
            .key = 0
        }
    };

    size_t event_count = sizeof(events) / sizeof(events[0]);

    for (size_t i = 0; i < event_count; i++) {
        DispatchEvent(&system, &events[i]);
        printf("\n");
    }

    printf("=== Final application state ===\n");
    printf("Button clicks: %d\n", button_state.click_count);
    printf("Key presses: %d\n", keyboard_state.key_count);

    printf("\nRegistered handlers: %zu\n", system.count);

    return 0;
}
