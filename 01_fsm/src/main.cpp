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

class OtaFSM {

private:

    State state_;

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
    void changeState(State next)
    {
        if (state_ == next)
            return;

        onExit(state_);

        std::cout << "[TRANSITION] 상태 변경\n";

        state_ = next;

        onEntry(state_);
    }

public:

    /* 생성자 */
    OtaFSM() : state_(State::IDLE)
    {
        onEntry(state_);
    }

    /* 현재 상태 조회 */
    State getState() const
    {
        return state_;
    }

    /* 이벤트 처리 */
    void transition(Event event,
                    const VehicleStatus& vehicle)
    {
        switch (state_) {

            case State::IDLE:

                if (event == Event::START) {
                    changeState(State::CHECK_VERSION);
                }
                break;

            case State::CHECK_VERSION:

                if (event == Event::CHECK_SUCCESS) {
                    changeState(State::WAIT_EVENT);
                }
                else if (event == Event::CHECK_FAIL) {
                    changeState(State::ERROR);
                }
                break;

            case State::WAIT_EVENT:

                if (event == Event::UPDATE_REQUEST) {

                    if (vehicle.isStopped &&
                        vehicle.batteryOK) {

                        changeState(State::INSTALL);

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
};

int main()
{
    OtaFSM fsm;

    VehicleStatus vehicle = {true, true};

    fsm.transition(Event::START, vehicle);
    fsm.transition(Event::CHECK_SUCCESS, vehicle);
    fsm.transition(Event::UPDATE_REQUEST, vehicle);

    return 0;
}