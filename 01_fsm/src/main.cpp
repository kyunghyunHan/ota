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
enum class Event {
  START,
  CHECK_SUCCESS,
  CHECK_FAIL,
  UPDATE_REQUEST,
  TIMEOUT,
  RECOVERY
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

  void onEntry() override {
    std::cout << "[ENTRY] 오류 처리\n";
    std::cout << "[ERROR] 오류 기록\n";
    std::cout << "[ERROR] 자원 정리\n";
    std::cout << "[ERROR] 복구 이벤트 대기\n";
  }

  void onExit() override { std::cout << "[EXIT] 오류 상태 종료\n"; }

  std::optional<State> handleEvent(Event event,
                                   const VehicleStatus &vehicle) override {

    if (event == Event::RECOVERY) {

      /* Recovery Guard Condition */
      if (vehicle.isStopped && vehicle.batteryOK) {

        return State::IDLE;
      }

      std::cout << "[RECOVERY] 복구 조건 불충족\n";
    }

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
class TimerManager {

private:
  EventQueue &eventQueue_;

  std::thread worker_;
  std::mutex mutex_;
  std::condition_variable cv_;

  bool cancelled_ = false;

public:
  explicit TimerManager(EventQueue &eventQueue) : eventQueue_(eventQueue) {}

  ~TimerManager() { stop(); }

  void start(std::chrono::milliseconds duration) {
    stop();

    {
      std::lock_guard<std::mutex> lock(mutex_);
      cancelled_ = false;
    }

    worker_ = std::thread([this, duration]() {
      std::unique_lock<std::mutex> lock(mutex_);

      bool cancelled =
          cv_.wait_for(lock, duration, [this]() { return cancelled_; });

      if (!cancelled) {
        eventQueue_.push(Event::TIMEOUT);
      }
    });
  }

  void stop() {
    {
      std::lock_guard<std::mutex> lock(mutex_);
      cancelled_ = true;
    }

    cv_.notify_all();

    if (worker_.joinable()) {
      worker_.join();
    }
  }
};
class OtaFSM {

private:
  std::unique_ptr<IState> currentState_;

  TimerManager timer_;

  int retryCount_ = 0;

  static constexpr int MAX_RETRY = 3;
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

    /* 기존 상태 타이머 종료 */
    timer_.stop();

    /* Exit Action */
    currentState_->onExit();

    /* Transition Action */
    executeTransitionAction(current, next, event);

    /* State Change */
    currentState_ = std::move(nextState);

    /* Entry Action */
    currentState_->onEntry();

    /* 새로운 상태 타이머 시작 */
    if (next == State::CHECK_VERSION) {

      retryCount_ = 0;

      timer_.start(std::chrono::seconds(5));
    }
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
    if (from == State::ERROR && to == State::IDLE && event == Event::RECOVERY) {

      retryCount_ = 0;

      std::cout << "[RECOVERY] 재시도 횟수 초기화\n";
      std::cout << "[RECOVERY] 오류 복구 완료\n";
    }
  }
  bool executeRetry() {
    if (retryCount_ >= MAX_RETRY) {

      std::cout << "[RETRY] 최대 재시도 횟수 초과\n";

      return false;
    }

    retryCount_++;

    std::cout << "[RETRY] " << retryCount_ << "/" << MAX_RETRY << "\n";

    /* 기존 타이머 종료 */
    timer_.stop();

    /* 버전 확인 재요청 (현재는 로그로 대체) */
    std::cout << "[RETRY] 버전 확인 재요청\n";

    /* 타이머 재시작 */
    timer_.start(std::chrono::seconds(5));

    return true;
  }

public:
  OtaFSM(EventQueue &eventQueue)
      : currentState_(createState(State::IDLE)), timer_(eventQueue) {
    currentState_->onEntry();
  }

  State getState() const { return currentState_->getState(); }

  void transition(Event event, const VehicleStatus &vehicle) {
    /* CHECK_VERSION 재시도 처리 */
    if (currentState_->getState() == State::CHECK_VERSION) {

      if (event == Event::CHECK_FAIL || event == Event::TIMEOUT) {

        if (executeRetry()) {
          return;
        }
      }

      if (event == Event::CHECK_SUCCESS) {
        retryCount_ = 0;
      }
    }

    auto nextState = currentState_->handleEvent(event, vehicle);

    if (nextState.has_value()) {

      changeState(nextState.value(), event);
    }
  }
};
int main() {
  EventQueue eventQueue;
  OtaFSM fsm(eventQueue);

  VehicleStatus vehicle = {true, true};

  std::thread consumer([&]() {
    while (auto event = eventQueue.pop()) {

      fsm.transition(event.value(), vehicle);

      if (fsm.getState() == State::INSTALL) {

        eventQueue.stop();
      }
    }
  });

  std::thread producer([&]() {
    /* 최초 버전 확인 */
    eventQueue.push(Event::START);

    /* 재시도 모두 실패할 때까지 대기 */
    std::this_thread::sleep_for(std::chrono::seconds(22));

    /* 오류 복구 */
    eventQueue.push(Event::RECOVERY);

    /* 다시 시작 */
    eventQueue.push(Event::START);

    /* 이번에는 정상 응답 */
    std::this_thread::sleep_for(std::chrono::seconds(2));

    eventQueue.push(Event::CHECK_SUCCESS);

    /* 업데이트 요청 */
    eventQueue.push(Event::UPDATE_REQUEST);
  });
  producer.join();
  consumer.join();

  return 0;
}