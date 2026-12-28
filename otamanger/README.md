# 차량용 OTA Manager 아키텍처 연습

차량에서 여러 ECU의 소프트웨어 업데이트를 조율하는 관리자의 모듈 경계와 책임을 연습한다.
기존 01~23 학습 모듈과 독립적으로 빌드한다. 현재는 main만 실행되며 실제 차량이나 시스템 서비스에 접근하지 않는다.

## 모듈별 책임

아래 표는 향후 구현할 역할을 설명한다. include에는 선언을, src의 같은 경로에는 구현을 둘 예정이다.

| 경로 | 책임 |
| --- | --- |
| config | ecu_config.json에 모의 ECU 구성, ota_config.json에 업데이트 정책을 둘 예정이다. 현재 두 파일은 빈 객체다. |
| core | 전체 흐름을 조율하고 공통 타입, 이벤트 큐, 타이머, 로그를 관리한다. |
| fsm | 이벤트에 따라 다음 상태를 결정한다. |
| fsm/states | 공통 상태 인터페이스와 각 단계의 동작을 분리한다. |
| communication | UDP, TCP, CAN, UART 통신과 HTTP 요청, SSE 이벤트 수신을 담당한다. |
| protocol | OTA 메시지를 변환하고 업데이트 명세를 읽는다. |
| management | 버전과 ECU 정보를 관리하고 안전 조건과 의존성을 확인한다. 다운로드, 전송, 재시도, 상태 점검, 복구, 트랜잭션과 결과 보고를 조율한다. |
| storage | 작업 기록, 캐시, 메타데이터와 모의 설치 슬롯을 관리한다. |
| security | 패키지 해시와 디지털 서명을 검증한다. |
| installer | 공통 설치 인터페이스 아래 RAUC, 펌웨어, 애플리케이션 설치 방식을 분리한다. |
| tests/unit | 개별 모듈의 입력과 결과를 검증한다. |
| tests/integration | Mock ECU로 여러 모듈이 함께 동작하는 흐름을 검증한다. |

## 학습 순서와 구현 과제

- [ ] OtaTypes, OtaMessage, Manifest에 공통 타입과 메시지, 명세 자료구조를 정의한다.
- [ ] IState와 IInstaller의 역할을 정하고 이벤트 큐와 상태 전이 규칙을 설계한다.
- [ ] 정상 사례로 버전 확인, 준비, 다운로드, 검증, 전송, 설치, 상태 점검, 확정 순서를 Mock ECU로 테스트한다.
- [ ] 실패 사례로 검증 실패 시 설치 중단과 설치 후 점검 실패 시 복구를 테스트한다.

위 다섯 타입 및 인터페이스 파일은 헤더만 둔다. 현재 두 테스트 디렉터리는 비어 있다.

## 독립 빌드와 실행

저장소 루트에서 C++17 컴파일러와 CMake로 실행한다. 정상 실행 시 출력 없이 종료 코드 0을 반환한다.

```sh
cmake -S otamanger -B otamanger/build
cmake --build otamanger/build
./otamanger/build/ota_otamanger
```

## 전체 디렉터리 구조

```text
otamanger/
├── CMakeLists.txt
├── README.md
├── config/
│   ├── ecu_config.json
│   └── ota_config.json
├── include/
│   ├── communication/
│   │   ├── CanTransport.hpp
│   │   ├── HttpClient.hpp
│   │   ├── SseClient.hpp
│   │   ├── TcpTransport.hpp
│   │   ├── UartTransport.hpp
│   │   └── UdpTransport.hpp
│   ├── core/
│   │   ├── EventQueue.hpp
│   │   ├── Logger.hpp
│   │   ├── OtaManager.hpp
│   │   ├── OtaTypes.hpp
│   │   └── TimerManager.hpp
│   ├── fsm/
│   │   ├── OtaFSM.hpp
│   │   └── states/
│   │       ├── CheckVersionState.hpp
│   │       ├── CommitState.hpp
│   │       ├── DownloadState.hpp
│   │       ├── ErrorState.hpp
│   │       ├── HealthCheckState.hpp
│   │       ├── IState.hpp
│   │       ├── IdleState.hpp
│   │       ├── InstallState.hpp
│   │       ├── PrepareState.hpp
│   │       ├── RollbackState.hpp
│   │       ├── TransferState.hpp
│   │       ├── VerifyState.hpp
│   │       └── WaitEventState.hpp
│   ├── installer/
│   │   ├── ApplicationInstaller.hpp
│   │   ├── FirmwareInstaller.hpp
│   │   ├── IInstaller.hpp
│   │   └── RaucInstaller.hpp
│   ├── management/
│   │   ├── DependencyManager.hpp
│   │   ├── DownloadManager.hpp
│   │   ├── EcuManager.hpp
│   │   ├── HealthManager.hpp
│   │   ├── RetryManager.hpp
│   │   ├── RollbackManager.hpp
│   │   ├── SafetyManager.hpp
│   │   ├── StatusReporter.hpp
│   │   ├── TransactionManager.hpp
│   │   ├── TransferManager.hpp
│   │   └── VersionManager.hpp
│   ├── protocol/
│   │   ├── Manifest.hpp
│   │   ├── ManifestParser.hpp
│   │   ├── MessageCodec.hpp
│   │   └── OtaMessage.hpp
│   ├── security/
│   │   ├── HashVerifier.hpp
│   │   └── SignatureVerifier.hpp
│   └── storage/
│       ├── CacheManager.hpp
│       ├── JournalManager.hpp
│       ├── MetadataManager.hpp
│       └── SlotManager.hpp
├── src/
│   ├── main.cpp
│   ├── communication/
│   │   ├── CanTransport.cpp
│   │   ├── HttpClient.cpp
│   │   ├── SseClient.cpp
│   │   ├── TcpTransport.cpp
│   │   ├── UartTransport.cpp
│   │   └── UdpTransport.cpp
│   ├── core/
│   │   ├── EventQueue.cpp
│   │   ├── Logger.cpp
│   │   ├── OtaManager.cpp
│   │   └── TimerManager.cpp
│   ├── fsm/
│   │   ├── OtaFSM.cpp
│   │   └── states/
│   │       ├── CheckVersionState.cpp
│   │       ├── CommitState.cpp
│   │       ├── DownloadState.cpp
│   │       ├── ErrorState.cpp
│   │       ├── HealthCheckState.cpp
│   │       ├── IdleState.cpp
│   │       ├── InstallState.cpp
│   │       ├── PrepareState.cpp
│   │       ├── RollbackState.cpp
│   │       ├── TransferState.cpp
│   │       ├── VerifyState.cpp
│   │       └── WaitEventState.cpp
│   ├── installer/
│   │   ├── ApplicationInstaller.cpp
│   │   ├── FirmwareInstaller.cpp
│   │   └── RaucInstaller.cpp
│   ├── management/
│   │   ├── DependencyManager.cpp
│   │   ├── DownloadManager.cpp
│   │   ├── EcuManager.cpp
│   │   ├── HealthManager.cpp
│   │   ├── RetryManager.cpp
│   │   ├── RollbackManager.cpp
│   │   ├── SafetyManager.cpp
│   │   ├── StatusReporter.cpp
│   │   ├── TransactionManager.cpp
│   │   ├── TransferManager.cpp
│   │   └── VersionManager.cpp
│   ├── protocol/
│   │   ├── ManifestParser.cpp
│   │   └── MessageCodec.cpp
│   ├── security/
│   │   ├── HashVerifier.cpp
│   │   └── SignatureVerifier.cpp
│   └── storage/
│       ├── CacheManager.cpp
│       ├── JournalManager.cpp
│       ├── MetadataManager.cpp
│       └── SlotManager.cpp
└── tests/
    ├── integration/
    └── unit/
```
