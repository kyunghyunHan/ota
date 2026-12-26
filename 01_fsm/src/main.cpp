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

/* Entry Action */
void onEntry(State state)
{
    switch (state) {
        case State::IDLE:
            std::cout << "[ENTRY] IDLE\n";
            break;

        case State::CHECK_VERSION:
            std::cout << "[ENTRY] 버전 확인 시작\n";
            break;

        case State::WAIT_EVENT:
            std::cout << "[ENTRY] 업데이트 알림 대기\n";
            break;

        case State::INSTALL:
            std::cout << "[ENTRY] 설치 준비\n";
            break;

        case State::ERROR:
            std::cout << "[ENTRY] 오류 처리\n";
            break;
    }
}

/* Exit Action */
void onExit(State state)
{
    switch (state) {
        case State::IDLE:
            std::cout << "[EXIT] IDLE\n";
            break;

        case State::CHECK_VERSION:
            std::cout << "[EXIT] 버전 확인 종료\n";
            break;

        case State::WAIT_EVENT:
            std::cout << "[EXIT] 알림 대기 종료\n";
            break;

        case State::INSTALL:
            std::cout << "[EXIT] 설치 상태 종료\n";
            break;

        case State::ERROR:
            std::cout << "[EXIT] 오류 상태 종료\n";
            break;
    }
}

/* 상태 변경 */
void changeState(State& current, State next)
{
    if (current == next)
        return;

    onExit(current);

    std::cout << "[TRANSITION] 상태 변경\n";

    current = next;

    onEntry(current);
}

/* FSM */
void transition(State& state, Event event,
                const VehicleStatus& vehicle)
{
    switch (state) {

        case State::IDLE:

            if (event == Event::START) {
                changeState(state, State::CHECK_VERSION);
            }
            break;

        case State::CHECK_VERSION:

            if (event == Event::CHECK_SUCCESS) {
                changeState(state, State::WAIT_EVENT);
            }
            else if (event == Event::CHECK_FAIL) {
                changeState(state, State::ERROR);
            }
            break;

        case State::WAIT_EVENT:

            if (event == Event::UPDATE_REQUEST) {

                // Guard
                if (vehicle.isStopped && vehicle.batteryOK) {

                    changeState(state, State::INSTALL);

                } else {
                    std::cout << "UPDATE BLOCKED\n";
                }
            }
            break;

        case State::INSTALL:
            break;

        case State::ERROR:
            break;
    }
}

int main()
{
    State state = State::IDLE;

    VehicleStatus vehicle = {true, true};

    onEntry(state);

    transition(state, Event::START, vehicle);
    transition(state, Event::CHECK_SUCCESS, vehicle);
    transition(state, Event::UPDATE_REQUEST, vehicle);

    return 0;
}