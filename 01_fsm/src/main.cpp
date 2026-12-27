#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>

/* 상태 정의 */
enum class State {
    IDLE,
    CHECK_VERSION,
    WAIT_EVENT,
    INSTALL,
    ERROR
};

/* 이벤트 정의 */
enum class Event {
    START,
    CHECK_SUCCESS,
    CHECK_FAIL,
    UPDATE_REQUEST
};

/* 차량 상태 */
struct VehicleStatus {
    bool isStopped;
    bool batteryOK;
};


/* =========================================
   State Interface
   ========================================= */

class IState {

public:

    virtual ~IState() = default;

    virtual State getState() const = 0;

    virtual void onEntry() = 0;

    virtual void onExit() = 0;

    virtual std::optional<State> handleEvent(
        Event event,
        const VehicleStatus& vehicle
    ) = 0;
};


/* =========================================
   IDLE State
   ========================================= */

class IdleState : public IState {

public:

    State getState() const override
    {
        return State::IDLE;
    }

    void onEntry() override
    {
        std::cout << "[ENTRY] IDLE\n";
    }

    void onExit() override
    {
        std::cout << "[EXIT] IDLE\n";
    }

    std::optional<State> handleEvent(
        Event event,
        const VehicleStatus&) override
    {
        if (event == Event::START) {
            return State::CHECK_VERSION;
        }

        return std::nullopt;
    }
};


/* =========================================
   CHECK_VERSION State
   ========================================= */

class CheckVersionState : public IState {

public:

    State getState() const override
    {
        return State::CHECK_VERSION;
    }

    void onEntry() override
    {
        std::cout << "[ENTRY] 버전 확인 시작\n";
    }

    void onExit() override
    {
        std::cout << "[EXIT] 버전 확인 종료\n";
    }

    std::optional<State> handleEvent(
        Event event,
        const VehicleStatus&) override
    {
        if (event == Event::CHECK_SUCCESS) {
            return State::WAIT_EVENT;
        }

        if (event == Event::CHECK_FAIL) {
            return State::ERROR;
        }

        return std::nullopt;
    }
};


/* =========================================
   WAIT_EVENT State
   ========================================= */

class WaitEventState : public IState {

public:

    State getState() const override
    {
        return State::WAIT_EVENT;
    }

    void onEntry() override
    {
        std::cout << "[ENTRY] 업데이트 알림 대기\n";
    }

    void onExit() override
    {
        std::cout << "[EXIT] 알림 대기 종료\n";
    }

    std::optional<State> handleEvent(
        Event event,
        const VehicleStatus& vehicle) override
    {
        if (event == Event::UPDATE_REQUEST) {

            /* Guard Condition */
            if (vehicle.isStopped &&
                vehicle.batteryOK) {

                return State::INSTALL;
            }

            std::cout << "UPDATE BLOCKED\n";
        }

        return std::nullopt;
    }
};


/* =========================================
   INSTALL State
   ========================================= */

class InstallState : public IState {

public:

    State getState() const override
    {
        return State::INSTALL;
    }

    void onEntry() override
    {
        std::cout << "[ENTRY] 설치 준비\n";
    }

    void onExit() override
    {
        std::cout << "[EXIT] 설치 상태 종료\n";
    }

    std::optional<State> handleEvent(
        Event,
        const VehicleStatus&) override
    {
        return std::nullopt;
    }
};


/* =========================================
   ERROR State
   ========================================= */

class ErrorState : public IState {

public:

    State getState() const override
    {
        return State::ERROR;
    }

    void onEntry() override
    {
        std::cout << "[ENTRY] 오류 처리\n";
    }

    void onExit() override
    {
        std::cout << "[EXIT] 오류 상태 종료\n";
    }

    std::optional<State> handleEvent(
        Event,
        const VehicleStatus&) override
    {
        return std::nullopt;
    }
};



class OtaFSM {

private:

    std::unique_ptr<IState> currentState_;

    std::unique_ptr<IState> createState(State state)
    {
        switch (state) {

            case State::IDLE:
                return std::make_unique<IdleState>();

            case State::CHECK_VERSION:
                return std::make_unique<CheckVersionState>();

            case State::WAIT_EVENT:
                return std::make_unique<WaitEventState>();

            case State::INSTALL:
                return std::make_unique<InstallState>();

            case State::ERROR:
                return std::make_unique<ErrorState>();
        }

        throw std::invalid_argument("Invalid state");
    }

    void changeState(State next)
    {
        if (currentState_->getState() == next)
            return;

        auto nextState = createState(next);

        currentState_->onExit();

        std::cout << "[TRANSITION] 상태 변경\n";

        currentState_ = std::move(nextState);

        currentState_->onEntry();
    }

public:

    OtaFSM()
        : currentState_(createState(State::IDLE))
    {
        currentState_->onEntry();
    }

    State getState() const
    {
        return currentState_->getState();
    }

    void transition(
        Event event,
        const VehicleStatus& vehicle)
    {
        auto nextState =
            currentState_->handleEvent(event, vehicle);

        if (nextState.has_value()) {
            changeState(nextState.value());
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