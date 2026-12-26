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

/* Action 함수 */

void checkVersion()
{
    std::cout << "[ACTION] 버전 확인\n";
}

void waitForEvent()
{
    std::cout << "[ACTION] 업데이트 알림 대기\n";
}

void prepareInstall()
{
    std::cout << "[ACTION] OTA 설치 준비\n";
}

void handleError()
{
    std::cout << "[ACTION] 오류 처리\n";
}

/* FSM */

State transition(State state, Event event,
                 const VehicleStatus& vehicle)
{
    switch (state) {

        case State::IDLE:

            if (event == Event::START) {

                checkVersion(); // Action

                return State::CHECK_VERSION;
            }
            break;

        case State::CHECK_VERSION:

            if (event == Event::CHECK_SUCCESS) {

                waitForEvent(); // Action

                return State::WAIT_EVENT;
            }

            if (event == Event::CHECK_FAIL) {

                handleError(); // Action

                return State::ERROR;
            }
            break;

        case State::WAIT_EVENT:

            if (event == Event::UPDATE_REQUEST) {

                // Guard
                if (vehicle.isStopped && vehicle.batteryOK) {

                    prepareInstall(); // Action

                    return State::INSTALL;
                }

                std::cout << "UPDATE BLOCKED\n";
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