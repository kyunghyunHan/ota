#include <iostream>

enum class State {
    IDLE,
    CHECK_VERSION,
    WAIT_EVENT
};

int main()
{
    State currentState = State::IDLE;

    while (true) {
        switch (currentState) {
            case State::IDLE:
                std::cout << "IDLE\n";

                currentState = State::CHECK_VERSION;
                break;

            case State::CHECK_VERSION:
                std::cout << "CHECK_VERSION\n";

                currentState = State::WAIT_EVENT;
                break;

            case State::WAIT_EVENT:
                std::cout << "WAIT_EVENT\n";

                return 0;
        }
    }
}