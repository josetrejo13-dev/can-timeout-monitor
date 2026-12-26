#ifndef MONITOR_H
#define MONITOR_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" { // works on C/C++, without depending on the exact standard version(compatibility technique)
#endif

#define CAN_TIMEOUT_MS 100U

typedef struct
{
    uint32_t last_ms;
    int timed_out;
} Monitor;

typedef enum
{
    NO_CHANGE = 0,
    TIMEOUT,
    RECOVERED
} Event;

Event update(Monitor *state, uint32_t now_ms, int received);

#ifdef __cplusplus
}
#endif

#endif /* MONITOR_H */
