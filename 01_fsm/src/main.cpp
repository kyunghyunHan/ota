#include <iostream>

enum class State {
    IDLE,
    CHECK_VERSION,
    WAIT_EVENT,
    ERROR
};

enum class Event {
    START,
    CHECK_SUCCESS,
    CHECK_FAIL
};

State transition(State state, Event event)
{
    switch (state) {

        case State::IDLE:
            if (event == Event::START)
                return State::CHECK_VERSION;
            break;

        case State::CHECK_VERSION:
            if (event == Event::CHECK_SUCCESS)
                return State::WAIT_EVENT;

            if (event == Event::CHECK_FAIL)
                return State::ERROR;
            break;

        default:
            break;
    }

    return state;
}

int main()
{
    State state = State::IDLE;

    state = transition(state, Event::START);

    state = transition(state, Event::CHECK_SUCCESS);

    if (state == State::WAIT_EVENT)
        std::cout << "WAIT_EVENT\n";

    return 0;
}