#include <iostream>

enum class State {
    IDLE,
    CHECK_VERSION,
    WAIT_EVENT,
    INSTALL,
    ERROR
};

enum class Event {
    START,
    CHECK_SUCCESS,
    CHECK_FAIL,
    UPDATE_REQUEST
};

struct VehicleStatus {
    bool isStopped;
    bool batteryOK;
};

State transition(State state, Event event,
                 const VehicleStatus& vehicle)
{
    switch (state) {

        case State::IDLE:

            if (event == Event::START) {
                std::cout << "IDLE -> CHECK_VERSION\n";

                return State::CHECK_VERSION;
            }
            break;

        case State::CHECK_VERSION:

            if (event == Event::CHECK_SUCCESS) {
                std::cout << "CHECK_VERSION -> WAIT_EVENT\n";

                return State::WAIT_EVENT;
            }

            if (event == Event::CHECK_FAIL) {
                std::cout << "CHECK_VERSION -> ERROR\n";

                return State::ERROR;
            }
            break;

        case State::WAIT_EVENT:

            if (event == Event::UPDATE_REQUEST) {

                // Guard
                if (vehicle.isStopped && vehicle.batteryOK) {

                    std::cout << "UPDATE ALLOWED\n";
                    std::cout << "WAIT_EVENT -> INSTALL\n";

                    return State::INSTALL;
                }

                std::cout << "UPDATE BLOCKED\n";
                std::cout << "WAIT_EVENT 유지\n";
            }
            break;

        case State::INSTALL:
            break;

        case State::ERROR:
            break;
    }

    return state;
}

int main()
{
    State state = State::IDLE;

    VehicleStatus vehicle = {true, true};

    state = transition(state, Event::START, vehicle);

    state = transition(state, Event::CHECK_SUCCESS, vehicle);

    state = transition(state, Event::UPDATE_REQUEST, vehicle);

    return 0;
}