#include <iostream>
#include <cstdint>

extern "C" {
#include "monitor.h"
}

static int failed = 0;

static void check(const char* name, Event actual, Event expected)
{
    if (actual == expected) {
        std::cout << "[PASS] " << name << '\n';
    } else {
        std::cout << "[FAIL] " << name << '\n';
        ++failed;
    }
}

int main()
{
    Monitor monitor = {0U, 0};

    check("Initial reception",
          update(&monitor, 0U, 1), NO_CHANGE);

    check("Before timeout",
          update(&monitor, 99U, 0), NO_CHANGE);

    check("Timeout detected",
          update(&monitor, 100U, 0), TIMEOUT);

    check("No duplicate timeout",
          update(&monitor, 150U, 0), NO_CHANGE);

    check("Communication recovered",
          update(&monitor, 180U, 1), RECOVERED);

    check("Reception at deadline",
          update(&monitor, 280U, 1), NO_CHANGE);

    Monitor rollover = {UINT32_MAX - 49U, 0};

    check("Timer rollover before timeout",
          update(&rollover, 49U, 0), NO_CHANGE);

    check("Timer rollover timeout",
          update(&rollover, 50U, 0), TIMEOUT);

    return failed == 0 ? 0 : 1;
}
