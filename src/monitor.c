#include "monitor.h"

Event update(Monitor *state, uint32_t now_ms, int received)
{
    uint32_t elapsed_ms;
    int expired;

    /* Update timestamp on valid CAN reception */
    if (received != 0)
    {
        state->last_ms = now_ms;
    }

    /* Calculate elapsed time */
    elapsed_ms = (uint32_t)(now_ms - state->last_ms);

    /* Evaluate communication timeout */
    expired = (elapsed_ms >= CAN_TIMEOUT_MS);

    /* Avoid duplicate notifications */
    if (expired == state->timed_out)
    {
        return NO_CHANGE;
    }

    /* Update communication state */
    state->timed_out = expired;

    if (expired != 0)
    {
        return TIMEOUT;
    }

    return RECOVERED;
}
