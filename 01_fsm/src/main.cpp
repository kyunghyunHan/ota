#include <chrono>
#include <condition_variable>
#include <iostream>
#include <memory>
#include <mutex>
#include <optional>
#include <queue>
#include <stdexcept>
#include <thread>
#include <utility>
/* 상태 정의 */
enum class State { IDLE, CHECK_VERSION, WAIT_EVENT, INSTALL, ERROR };

/* 이벤트 정의 */
enum class Event { START, CHECK_SUCCESS, CHECK_FAIL, UPDATE_REQUEST, TIMEOUT };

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

  virtual std::optional<State> handleEvent(Event event,
                                           const VehicleStatus &vehicle) = 0;
};

/* =========================================
   IDLE State
   ========================================= */

class IdleState : public IState {

public:
  State getState() const override { return State::IDLE; }

  void onEntry() override { std::cout << "[ENTRY] IDLE\n"; }

  void onExit() override { std::cout << "[EXIT] IDLE\n"; }

  std::optional<State> handleEvent(Event event,
                                   const VehicleStatus &) override {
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
  State getState() const override { return State::CHECK_VERSION; }

  void onEntry() override { std::cout << "[ENTRY] 버전 확인 시작\n"; }

  void onExit() override { std::cout << "[EXIT] 버전 확인 종료\n"; }

  std::optional<State> handleEvent(Event event,
                                   const VehicleStatus &) override {
    if (event == Event::CHECK_SUCCESS) {
      return State::WAIT_EVENT;
    }

    if (event == Event::CHECK_FAIL) {
      return State::ERROR;
    }
    if (event == Event::TIMEOUT) {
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
  State getState() const override { return State::WAIT_EVENT; }

  void onEntry() override { std::cout << "[ENTRY] 업데이트 알림 대기\n"; }

  void onExit() override { std::cout << "[EXIT] 알림 대기 종료\n"; }

  std::optional<State> handleEvent(Event event,
                                   const VehicleStatus &vehicle) override {
    if (event == Event::UPDATE_REQUEST) {

      /* Guard Condition */
      if (vehicle.isStopped && vehicle.batteryOK) {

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
  State getState() const override { return State::INSTALL; }

  void onEntry() override { std::cout << "[ENTRY] 설치 준비\n"; }

  void onExit() override { std::cout << "[EXIT] 설치 상태 종료\n"; }

  std::optional<State> handleEvent(Event, const VehicleStatus &) override {
    return std::nullopt;
  }
};

/* =========================================
   ERROR State
   ========================================= */

class ErrorState : public IState {

public:
  State getState() const override { return State::ERROR; }

  void onEntry() override { std::cout << "[ENTRY] 오류 처리\n"; }

  void onExit() override { std::cout << "[EXIT] 오류 상태 종료\n"; }

  std::optional<State> handleEvent(Event, const VehicleStatus &) override {
    return std::nullopt;
  }
};

class EventQueue {

private:
  std::queue<Event> queue_;

  std::mutex mutex_;
  std::condition_variable cv_;

  bool stopped_ = false;

public:
  bool push(Event event) {
    {
      std::lock_guard<std::mutex> lock(mutex_);

      if (stopped_) {
        return false;
      }

      queue_.push(event);
    }

    cv_.notify_one();

    return true;
  }

  std::optional<Event> pop() {
    std::unique_lock<std::mutex> lock(mutex_);

    cv_.wait(lock, [this]() { return !queue_.empty() || stopped_; });

    if (queue_.empty()) {
      return std::nullopt;
    }

    Event event = queue_.front();
    queue_.pop();

    return event;
  }

  void stop() {
    {
      std::lock_guard<std::mutex> lock(mutex_);
      stopped_ = true;
    }

    cv_.notify_all();
  }
};

class OtaFSM {

private:
  std::unique_ptr<IState> currentState_;

  std::unique_ptr<IState> createState(State state) {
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

  void changeState(State next, Event event) {
    State current = currentState_->getState();

    if (current == next)
      return;

    auto nextState = createState(next);

    /* Exit Action */
    currentState_->onExit();

    /* Transition Action */
    executeTransitionAction(current, next, event);

    /* State Change */
    currentState_ = std::move(nextState);

    /* Entry Action */
    currentState_->onEntry();
  }
  void executeTransitionAction(State from, State to, Event event) {
    if (from == State::CHECK_VERSION && to == State::WAIT_EVENT &&
        event == Event::CHECK_SUCCESS) {

      std::cout << "[ACTION] 버전 확인 성공 기록\n";
    }

    if (from == State::CHECK_VERSION && to == State::ERROR &&
        event == Event::CHECK_FAIL) {

      std::cout << "[ACTION] 버전 확인 실패 기록\n";
    }

    if (from == State::WAIT_EVENT && to == State::INSTALL &&
        event == Event::UPDATE_REQUEST) {

      std::cout << "[ACTION] 업데이트 승인 기록\n";
    }
    if (from == State::CHECK_VERSION && to == State::ERROR &&
        event == Event::TIMEOUT) {

      std::cout << "[ACTION] 버전 확인 시간 초과\n";
    }
  }

public:
  OtaFSM() : currentState_(createState(State::IDLE)) {
    currentState_->onEntry();
  }

  State getState() const { return currentState_->getState(); }

  void transition(Event event, const VehicleStatus &vehicle) {
    auto nextState = currentState_->handleEvent(event, vehicle);

    if (nextState.has_value()) {
      changeState(nextState.value(), event);
    }
  }
};

int main() {
  OtaFSM fsm;
  EventQueue eventQueue;

  VehicleStatus vehicle = {true, true};

  std::thread consumer([&]() {
    while (auto event = eventQueue.pop()) {

      fsm.transition(event.value(), vehicle);
    }
  });

  /* Producer Thread */
  std::thread producer([&]() {
    eventQueue.push(Event::START);

    // 5초 동안 응답이 없는 상황 가정
    std::this_thread::sleep_for(std::chrono::seconds(5));

    eventQueue.push(Event::TIMEOUT);

    eventQueue.stop();
  });

  producer.join();
  consumer.join();

  return 0;
}