# OTA Manager 알고리즘 학습 (C++17)

차량 OTA의 상태 관리, 전송, 복구, 확정을 단계별로 직접 구현하는 학습 저장소입니다.
각 프로그램은 안내 문구를 출력하는 최소 실행 골격이며 알고리즘, Mock ECU, 단위 테스트는 TODO입니다.
외부 패키지와 실제 하드웨어 없이 골격을 빌드하고 실행할 수 있습니다.

## 개발 환경

- Linux 또는 macOS
- C++17 지원 컴파일러: GCC, Clang, Apple Clang
- CMake 3.16 이상 및 Make 또는 Ninja
- 플랫폼 전용 API 없이 C++ 표준 라이브러리부터 사용합니다.

## 디렉터리 구조

현재 저장소 자체가 `ota/`입니다. 내부에 `ota/`를 한 번 더 만들지 않습니다.

```text
ota/
├── README.md
├── CMakeLists.txt
├── Makefile
├── .gitignore
├── AGENTS.md
├── 01_fsm/
├── 02_version_management/
├── 03_manifest_parsing/
├── 04_integrated_ab_management/
├── 05_ecu_inventory/
├── 06_dependency_planner/
├── 07_safety_gate/
├── 08_download_manager/
├── 09_integrity_verification/
├── 10_chunk_transfer/
├── 11_timeout_retry/
├── 12_idempotency/
├── 13_local_rollback/
├── 14_global_rollback/
├── 15_persistent_journal/
├── 16_power_loss_recovery/
├── 17_health_check/
├── 18_transaction_commit/
├── 19_cache_management/
├── 20_application_ab/
├── 21_event_notification/
├── 22_status_reporting/
└── 23_integrated_ota_manager/
```

23개 모듈 모두 다음 구조를 갖습니다.

```text
<모듈>/
├── README.md
├── CMakeLists.txt
├── include/
├── src/
│   └── main.cpp
└── tests/
```

`include/`와 `tests/`는 현재 빈 디렉터리입니다. Git은 빈 디렉터리를 추적하지 않으므로
새 체크아웃에서는 아래 명령으로 복원하거나 첫 헤더/테스트 작성 시 생성하세요.

```bash
for dir in [0-9][0-9]_*/; do
    mkdir -p "${dir}include" "${dir}tests"
done
```

## 전체 빌드와 실행

저장소 루트에서 실행합니다.

Make는 C++17 컴파일러로 직접 빌드하며, 실행 파일은 루트의 `ota` 하나로 통일합니다.

```bash
make           # 전체를 순서대로 빌드, 마지막 23번의 ota 하나만 유지
make 01-run    # 01_fsm 빌드 후 실행
make 02-run    # 02_version_management 빌드 후 실행
make 23-run    # 23_integrated_ota_manager 빌드 후 실행
make 01-build  # 01_fsm만 빌드
./ota          # 마지막으로 빌드한 모듈 실행
make clean     # ota 삭제
make help      # 사용법
```

`01-run`부터 `23-run`까지 지원하며, 실행 전에 해당 모듈을 `-o ota`로 다시 빌드합니다.
다른 모듈로 바꾸면 같은 파일을 덮어씁니다. `make -j`를 사용해도 공유 출력은 순서대로 빌드합니다.
현재 `01_fsm/` 안에 있다면 `cd ..`로 저장소 루트에 이동한 뒤 실행하세요.
컴파일러는 `make CXX=clang++ 01-run`처럼 지정할 수 있습니다. Make 빌드에는 CMake가 필요하지 않습니다.

기존 CMake 프로젝트도 별도로 사용할 수 있습니다. 아래 CMake 방식은 모듈별 실행 파일과
중간 빌드 파일을 `build/` 안에 생성합니다. 단일 실행 파일만 원하면 위 Make 방식을 사용하세요.

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
./build/01_fsm/ota_01_fsm
```

특정 타깃만 빌드할 수도 있습니다.

```bash
cmake --build build --target ota_23_integrated_ota_manager
```

## 모듈 목록 및 실행 방법

Make에서는 `make 01-run`부터 `make 23-run`까지 사용합니다.
아래 표의 경로는 CMake 전체 빌드를 별도로 수행했을 때 사용하는 실행 경로입니다.

| 모듈 | 학습 주제 | 실행 명령 |
| --- | --- | --- |
| [01_fsm](01_fsm/README.md) | 유한 상태 머신 | `./build/01_fsm/ota_01_fsm` |
| [02_version_management](02_version_management/README.md) | 버전 관리 | `./build/02_version_management/ota_02_version_management` |
| [03_manifest_parsing](03_manifest_parsing/README.md) | 매니페스트 파싱 | `./build/03_manifest_parsing/ota_03_manifest_parsing` |
| [04_integrated_ab_management](04_integrated_ab_management/README.md) | 펌웨어 A/B 관리 | `./build/04_integrated_ab_management/ota_04_integrated_ab_management` |
| [05_ecu_inventory](05_ecu_inventory/README.md) | ECU 인벤토리 | `./build/05_ecu_inventory/ota_05_ecu_inventory` |
| [06_dependency_planner](06_dependency_planner/README.md) | 의존성 계획 | `./build/06_dependency_planner/ota_06_dependency_planner` |
| [07_safety_gate](07_safety_gate/README.md) | 안전 조건 게이트 | `./build/07_safety_gate/ota_07_safety_gate` |
| [08_download_manager](08_download_manager/README.md) | 다운로드 관리 | `./build/08_download_manager/ota_08_download_manager` |
| [09_integrity_verification](09_integrity_verification/README.md) | 무결성 검증 | `./build/09_integrity_verification/ota_09_integrity_verification` |
| [10_chunk_transfer](10_chunk_transfer/README.md) | 청크 전송 | `./build/10_chunk_transfer/ota_10_chunk_transfer` |
| [11_timeout_retry](11_timeout_retry/README.md) | 타임아웃과 재시도 | `./build/11_timeout_retry/ota_11_timeout_retry` |
| [12_idempotency](12_idempotency/README.md) | 멱등성 | `./build/12_idempotency/ota_12_idempotency` |
| [13_local_rollback](13_local_rollback/README.md) | 로컬 롤백 | `./build/13_local_rollback/ota_13_local_rollback` |
| [14_global_rollback](14_global_rollback/README.md) | 전체 롤백 | `./build/14_global_rollback/ota_14_global_rollback` |
| [15_persistent_journal](15_persistent_journal/README.md) | 영속 저널 | `./build/15_persistent_journal/ota_15_persistent_journal` |
| [16_power_loss_recovery](16_power_loss_recovery/README.md) | 전원 중단 복구 | `./build/16_power_loss_recovery/ota_16_power_loss_recovery` |
| [17_health_check](17_health_check/README.md) | 건강 확인 | `./build/17_health_check/ota_17_health_check` |
| [18_transaction_commit](18_transaction_commit/README.md) | 트랜잭션 확정 | `./build/18_transaction_commit/ota_18_transaction_commit` |
| [19_cache_management](19_cache_management/README.md) | 캐시 관리 | `./build/19_cache_management/ota_19_cache_management` |
| [20_application_ab](20_application_ab/README.md) | 애플리케이션 A/B | `./build/20_application_ab/ota_20_application_ab` |
| [21_event_notification](21_event_notification/README.md) | 이벤트 통지 | `./build/21_event_notification/ota_21_event_notification` |
| [22_status_reporting](22_status_reporting/README.md) | 상태 보고 | `./build/22_status_reporting/ota_22_status_reporting` |
| [23_integrated_ota_manager](23_integrated_ota_manager/README.md) | 통합 OTA Manager | `./build/23_integrated_ota_manager/ota_23_integrated_ota_manager` |

## 독립 빌드

모든 모듈은 루트 프로젝트 없이도 구성할 수 있습니다. 다음 예에서 모듈 이름을 바꾸면 됩니다.

```bash
cmake -S 01_fsm -B 01_fsm/build -DCMAKE_BUILD_TYPE=Debug
cmake --build 01_fsm/build --parallel
./01_fsm/build/ota_01_fsm
```

위 실행 경로는 기본 Make/Ninja 단일 구성 생성기 기준입니다.
Xcode 또는 Ninja Multi-Config 사용 시 `cmake --build ... --config Debug`로 빌드하고
실행 파일의 상위 경로에 `Debug/`를 추가합니다.

## 테스트 추가

현재 알고리즘 단위 테스트는 등록되어 있지 않습니다. 실행 골격의 종료 코드 0은
알고리즘 정확성 검증을 의미하지 않습니다. `BUILD_TESTING`은 기본 ON이며,
각 모듈의 `tests/CMakeLists.txt`가 생기면 전체 및 독립 빌드에서 자동으로 포함합니다.

예를 들어 `01_fsm/tests/fsm_tests.cpp`를 작성한 뒤
`01_fsm/tests/CMakeLists.txt`에 다음처럼 등록할 수 있습니다.

```cmake
add_executable(ota_01_fsm_tests fsm_tests.cpp)
target_compile_features(ota_01_fsm_tests PRIVATE cxx_std_17)
set_target_properties(ota_01_fsm_tests PROPERTIES CXX_EXTENSIONS OFF)
target_include_directories(ota_01_fsm_tests PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../include")
# TODO: 구현을 라이브러리로 추출한 후 target_link_libraries로 연결하세요.
add_test(NAME ota_01_fsm_unit COMMAND ota_01_fsm_tests)
```

테스트 파일을 추가한 뒤 다시 구성하고 실행합니다.

```bash
cmake -S . -B build
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Mock ECU와 통합 방향

각 모듈에서 필요한 최소 인터페이스부터 정의하고 메모리 기반 Mock ECU로 실습합니다.
ECU ID, 버전, A/B 슬롯, 통신 결과, 응답 지연 등을 테스트 입력으로 주입하세요.
시간이 필요한 기능은 가상 시계, 파일이 필요한 기능은 테스트 전용 임시 디렉터리를 사용합니다.

01~22의 구현이 쌓이면 `main.cpp` 외의 코드를 `add_library()` 타깃으로 분리하고,
각 실행 프로그램과 테스트가 그 라이브러리를 사용하도록 바꿉니다.
23번은 필요한 라이브러리를 `target_link_libraries()`로 연결하는 조율 계층으로 구성합니다.
실행 파일끼리 링크하거나 다른 모듈의 `main.cpp`를 포함하지 않습니다.
독립 빌드에서 다른 모듈을 사용할 경우 명시적인 `add_subdirectory()`와 타깃 존재 여부 검사를 설계하세요.

권장 흐름은 매니페스트/인벤토리 → 버전/의존성 계획 → 안전 조건 → 다운로드/캐시 →
무결성 검증 → 전송/A/B 설치 → 건강 확인 → 확정입니다.
FSM, 저널, 재시도, 멱등성, 복구, 이벤트 및 보고는 이 흐름 전반에서 함께 동작합니다.

## 저장소 전환 기록

- 기존 Rust 파일 `Cargo.toml`, `Cargo.lock`을 삭제했습니다.
- `src/main.rs`는 작업 시작 전 이미 삭제된 Git 변경 상태였으며 재생성하지 않았습니다.
- 남아 있던 빈 `src/` 디렉터리를 제거했습니다. Rust 빌드 산출물은 없었습니다.
- 기존 README, .gitignore, AGENTS.md를 C++17 학습 프로젝트에 맞게 갱신했습니다.
- `.git` 및 Git 설정은 유지하며 저장소 외부와 실제 SDV-OTA-Platform은 변경하지 않습니다.

## 골격 빌드 검증 결과

- 검증 환경: macOS arm64, Apple Clang 21.0.0, CMake 4.4.3
- 전체 구성 및 빌드: 23/23 타깃 성공
- 전체 빌드 실행 파일: 23/23 실행 성공 및 안내 문구 확인
- 각 모듈 독립 구성, 빌드 및 실행: 23/23 성공
- 디렉터리 구조, README 필수 항목, TODO 및 Rust 파일 정리 확인 완료
- CTest 등록 테스트: 0개. 알고리즘 단위 테스트는 학습 중 추가해야 합니다.
- Linux 호환 표준 C++17/CMake로 구성했으며 Linux에서의 실제 빌드는 아직 검증하지 않았습니다.
