#include "monitor.h"

#include <iostream>
#include <sstream>
#include <string>
#include <cstdint>

int main()
{
    Monitor state{};

    std::string line;
    long long previous = 0;

    while (std::getline(std::cin, line))
    {
        std::istringstream row(line);

        long long now_ms;
        std::string can_id;
        std::string extra;

        /* Validate input */
        if (!(row >> now_ms >> can_id) ||
            (row >> extra) ||
            now_ms < previous ||
            now_ms > UINT32_MAX ||
            (can_id != "123" &&
             can_id != "456" &&
             can_id != "-"))
        {
            std::cerr << "Invalid sample: "
                      << line << '\n';

            return 2;
        }

        previous = now_ms;

        /* CAN ID filtering */
        bool received = (can_id == "123");

        /* Call C monitoring module */
        Event event = update(
            &state,
            static_cast<uint32_t>(now_ms),
            received
        );

        switch (event)
        {
            case TIMEOUT:
                std::cout << now_ms
                          << " TIMEOUT\n";
                break;

            case RECOVERED:
                std::cout << now_ms
                          << " RECOVERED\n";
                break;

            case NO_CHANGE:
                break;
        }
    }

    return std::cin.bad() ? 1 : 0;
}
