# 16_power_loss_recovery — 전원 중단 복구

> 현재 상태: 실행 골격만 제공됩니다. 아래 기능과 테스트는 직접 구현할 학습 과제입니다.

## 알고리즘의 목적

임의 단계에서 중단된 OTA 작업의 재개 또는 복구 방향을 결정한다.

## 실제 차량 OTA에서 담당하는 역할

전원 복구 후 ECU 실제 상태와 기록의 차이를 조정한다.

## 동작 순서

1. 저널의 마지막 유효 상태 읽기
2. Mock ECU의 현재 슬롯과 작업 상태 조회
3. 기록과 실제 상태 대조
4. 재개, 롤백 또는 수동 확인 필요 상태 결정

## 필요한 자료구조

- RecoveryContext
- 저널 상태와 실제 ECU 상태
- RecoveryAction

## 구현해야 할 기능

- 단계별 중단 지점 주입
- 실제 상태와 기록 불일치 처리
- 반복 복구의 멱등성

## 정상 및 실패 테스트 시나리오

### 정상

- 다운로드 중단 후 재개
- 슬롯 전환 후 기록 전 중단 상태 복구

### 실패

- 저널 손상 또는 ECU 미응답 시 확정 보류
- 재개 중 다시 중단되어도 복구 판단 유지

Mock ECU, 가상 시계, 메모리 저장소 등 필요한 대역만 직접 작성하고, 실제 하드웨어나 네트워크 없이 결과를 재현하세요.

## 구현 완료 체크리스트

- [ ] 단계별 중단 지점 주입
- [ ] 실제 상태와 기록 불일치 처리
- [ ] 반복 복구의 멱등성
- [ ] 정상 및 실패 테스트 작성
- [ ] 경계값과 반복 실행 결과 확인
- [ ] 전체 빌드와 독립 빌드 성공
- [ ] 23번 통합 모듈에 제공할 인터페이스와 오류 계약 정리

## 빌드와 실행

저장소 루트에서 독립 빌드:

```bash
cmake -S 16_power_loss_recovery -B 16_power_loss_recovery/build
cmake --build 16_power_loss_recovery/build
./16_power_loss_recovery/build/ota_16_power_loss_recovery
```

전체 빌드 후 실행:

```bash
./build/16_power_loss_recovery/ota_16_power_loss_recovery
```

`include/`는 공개 헤더, `src/`는 구현, `tests/`는 단위 테스트용입니다.
테스트를 추가할 때 `tests/CMakeLists.txt`에 테스트 타깃과 `add_test()`를 정의하세요.
루트 README의 예제를 참고하세요. 현재 등록된 단위 테스트는 없습니다.
