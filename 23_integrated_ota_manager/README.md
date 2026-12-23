# 23_integrated_ota_manager — 통합 OTA Manager

> 현재 상태: 실행 골격만 제공됩니다. 아래 기능과 테스트는 직접 구현할 학습 과제입니다.

## 알고리즘의 목적

01~22 모듈을 연결해 Mock ECU 대상 OTA 흐름을 조율한다.

## 실제 차량 OTA에서 담당하는 역할

계획, 안전 확인, 전송, 설치, 복구, 확정, 보고의 전체 수명주기를 관리한다.

## 동작 순서

1. 인벤토리와 매니페스트를 읽고 버전 및 의존성 계획 수립
2. 안전 조건 확인 후 캐시 조회, 다운로드 및 무결성 확인
3. 청크 전송과 A/B 설치를 FSM 및 저널로 추적
4. 건강 확인 후 확정하거나 로컬 및 전체 롤백 수행
5. 전원 중단 시 복구하고 이벤트 및 상태 보고

## 필요한 자료구조

- OtaManager와 UpdateContext
- 모듈 인터페이스와 MockEcu
- UpdatePlan, Transaction, Journal
- MockClock, MockTransport, MockStorage

## 구현해야 할 기능

- 모듈 간 호출 계약 정의
- 성공 경로 연결
- 실패 주입과 복구 흐름 연결
- 상태 및 오류 보고 통합

## 정상 및 실패 테스트 시나리오

### 정상

- 단일 ECU 업데이트부터 확정까지 완료
- 의존성이 있는 여러 ECU 업데이트 완료
- 캐시 재사용 및 중단 후 재개

### 실패

- 전송 실패, 무결성 실패, 건강 확인 실패 시나리오
- 두 번째 ECU 실패 시 전체 롤백
- 확정 도중 전원 중단 후 재실행 시 일관성 확인

Mock ECU, 가상 시계, 메모리 저장소 등 필요한 대역만 직접 작성하고, 실제 하드웨어나 네트워크 없이 결과를 재현하세요.

## 구현 완료 체크리스트

- [ ] 모듈 간 호출 계약 정의
- [ ] 성공 경로 연결
- [ ] 실패 주입과 복구 흐름 연결
- [ ] 상태 및 오류 보고 통합
- [ ] 정상 및 실패 테스트 작성
- [ ] 경계값과 반복 실행 결과 확인
- [ ] 전체 빌드와 독립 빌드 성공
- [ ] 23번 통합 모듈에 제공할 인터페이스와 오류 계약 정리

## 빌드와 실행

저장소 루트에서 독립 빌드:

```bash
cmake -S 23_integrated_ota_manager -B 23_integrated_ota_manager/build
cmake --build 23_integrated_ota_manager/build
./23_integrated_ota_manager/build/ota_23_integrated_ota_manager
```

전체 빌드 후 실행:

```bash
./build/23_integrated_ota_manager/ota_23_integrated_ota_manager
```

`include/`는 공개 헤더, `src/`는 구현, `tests/`는 단위 테스트용입니다.
테스트를 추가할 때 `tests/CMakeLists.txt`에 테스트 타깃과 `add_test()`를 정의하세요.
루트 README의 예제를 참고하세요. 현재 등록된 단위 테스트는 없습니다.
