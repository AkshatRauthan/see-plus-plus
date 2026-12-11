#include <stdio.h>
#include <stddef.h>

/*
 * A callback receives:
 * 1. An event value.
 * 2. A context pointer containing caller-owned state.
 */
typedef void (*EventCallback)(int event, void *context);

/*
 * Each counter maintains independent state.
 */
typedef struct {
    const char *name;
    int event_count;
    int last_event;
} EventCounter;

/*
 * Callback implementation.
 *
 * The context pointer identifies which EventCounter instance
 * should be updated.
 */
void CountEvent(int event, void *context) {
    EventCounter *counter = context;

    if (counter == NULL) {
        return;
    }

    counter->event_count++;
    counter->last_event = event;

    printf("%s received event %d\n", counter->name, event);
}

/*
 * A simple event source.
 *
 * It does not need to know the concrete type of the callback's
 * context. It only forwards the context pointer.
 */
void EmitEvent(EventCallback callback, void *context, int event) {
    if (callback == NULL) {
        return;
    }

    callback(event, context);
}

/*
 * State for a running total.
 */
typedef struct {
    int total;
    int event_count;
} TotalState;

/*
 * This callback maintains a running total.
 */
void AddToTotal(int event, void *context) {
    TotalState *state = context;

    if (state == NULL) {
        return;
    }

    state->total += event;
    state->event_count++;
}

/*
 * State for tracking the largest event.
 */
typedef struct {
    int largest;
    int has_value;
} MaximumState;

/*
 * This callback tracks the largest event received.
 */
void TrackMaximum(int event, void *context) {
    MaximumState *state = context;

    if (state == NULL) {
        return;
    }

    if (!state->has_value || event > state->largest) {
        state->largest = event;
        state->has_value = 1;
    }
}

int main(void) {
    /*
     * Two independent state objects use the same callback.
     */
    EventCounter first = {
        .name = "First counter",
        .event_count = 0,
        .last_event = 0
    };

    EventCounter second = {
        .name = "Second counter",
        .event_count = 0,
        .last_event = 0
    };

    printf("=== Independent callback state ===\n");

    EmitEvent(CountEvent, &first, 10);
    EmitEvent(CountEvent, &second, 20);
    EmitEvent(CountEvent, &first, 30);
    EmitEvent(CountEvent, &second, 40);

    printf("\nFirst counter: %d events, last event %d\n",
           first.event_count, first.last_event);

    printf("Second counter: %d events, last event %d\n",
           second.event_count, second.last_event);

    /*
     * Different callbacks can maintain completely different
     * state using the same generic event interface.
     */
    TotalState total = {
        .total = 0,
        .event_count = 0
    };

    MaximumState maximum = {
        .largest = 0,
        .has_value = 0
    };

    const int events[] = {15, 8, 42, 23, 67, 12};
    const size_t event_count = sizeof(events) / sizeof(events[0]);

    printf("\n=== Multiple stateful callbacks ===\n");

    for (size_t i = 0; i < event_count; i++) {
        EmitEvent(AddToTotal, &total, events[i]);
        EmitEvent(TrackMaximum, &maximum, events[i]);
    }

    printf("Running total: %d\n", total.total);
    printf("Events processed: %d\n", total.event_count);
    printf("Maximum event: %d\n", maximum.largest);

    return 0;
}
