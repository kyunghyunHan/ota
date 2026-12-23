# 04_integrated_ab_management — 펌웨어 A/B 관리

> 현재 상태: 실행 골격만 제공됩니다. 아래 기능과 테스트는 직접 구현할 학습 과제입니다.

## 알고리즘의 목적

ECU 펌웨어의 활성 슬롯과 후보 슬롯을 관리한다.

## 실제 차량 OTA에서 담당하는 역할

현재 실행 이미지를 유지하면서 비활성 슬롯에 업데이트를 준비한다.

## 동작 순서

1. Mock ECU의 A/B 슬롯 상태 조회
2. 비활성 슬롯에 후보 이미지 준비
3. 검증 완료 후 다음 부팅 슬롯 지정
4. 부팅 결과에 따라 확정 또는 원래 슬롯 복원

## 필요한 자료구조

- SlotId와 SlotState
- MockEcu 슬롯 메타데이터
- 부팅 시도 횟수와 이전 슬롯

## 구현해야 할 기능

- 활성 슬롯 덮어쓰기 방지
- 후보 슬롯 준비와 전환
- 실패 시 슬롯 복귀

## 정상 및 실패 테스트 시나리오

### 정상

- A 실행 중 B 준비 후 B로 전환
- 건강 확인 성공 후 B 확정

### 실패

- 후보 준비 실패 시 A 유지
- B 부팅 실패 또는 시도 한도 초과 시 A 복귀

Mock ECU, 가상 시계, 메모리 저장소 등 필요한 대역만 직접 작성하고, 실제 하드웨어나 네트워크 없이 결과를 재현하세요.

## 구현 완료 체크리스트

- [ ] 활성 슬롯 덮어쓰기 방지
- [ ] 후보 슬롯 준비와 전환
- [ ] 실패 시 슬롯 복귀
- [ ] 정상 및 실패 테스트 작성
- [ ] 경계값과 반복 실행 결과 확인
- [ ] 전체 빌드와 독립 빌드 성공
- [ ] 23번 통합 모듈에 제공할 인터페이스와 오류 계약 정리

## 빌드와 실행

저장소 루트에서 독립 빌드:

```bash
cmake -S 04_integrated_ab_management -B 04_integrated_ab_management/build
cmake --build 04_integrated_ab_management/build
./04_integrated_ab_management/build/ota_04_integrated_ab_management
```

전체 빌드 후 실행:

```bash
./build/04_integrated_ab_management/ota_04_integrated_ab_management
```

`include/`는 공개 헤더, `src/`는 구현, `tests/`는 단위 테스트용입니다.
테스트를 추가할 때 `tests/CMakeLists.txt`에 테스트 타깃과 `add_test()`를 정의하세요.
루트 README의 예제를 참고하세요. 현재 등록된 단위 테스트는 없습니다.
