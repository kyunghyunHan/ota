# 02_version_management — 버전 관리

> 현재 상태: 실행 골격만 제공됩니다. 아래 기능과 테스트는 직접 구현할 학습 과제입니다.

## 알고리즘의 목적

현재 버전과 목표 버전을 비교하고 업데이트 가능 여부를 판단한다.

## 실제 차량 OTA에서 담당하는 역할

ECU별 버전 정책에 따라 업그레이드와 허용된 복구를 구분한다.

## 동작 순서

1. 버전 문자열 입력
2. 구성 요소 파싱과 형식 검사
3. 정책에 따라 현재 버전과 목표 버전 비교
4. 업데이트 여부와 사유 반환

## 필요한 자료구조

- Version 구조체: major, minor, patch
- VersionPolicy
- 비교 결과 enum

## 구현해야 할 기능

- 학습용 major.minor.patch 형식 정의
- 숫자 단위 비교
- 동일 버전 및 다운그레이드 정책

## 정상 및 실패 테스트 시나리오

### 정상

- 1.9.0보다 1.10.0이 높은 버전으로 판정
- 동일 버전은 업데이트 불필요 판정

### 실패

- 누락 필드, 음수, 숫자 범위 초과 거부
- 정책상 금지된 다운그레이드 거부

Mock ECU, 가상 시계, 메모리 저장소 등 필요한 대역만 직접 작성하고, 실제 하드웨어나 네트워크 없이 결과를 재현하세요.

## 구현 완료 체크리스트

- [ ] 학습용 major.minor.patch 형식 정의
- [ ] 숫자 단위 비교
- [ ] 동일 버전 및 다운그레이드 정책
- [ ] 정상 및 실패 테스트 작성
- [ ] 경계값과 반복 실행 결과 확인
- [ ] 전체 빌드와 독립 빌드 성공
- [ ] 23번 통합 모듈에 제공할 인터페이스와 오류 계약 정리

## 빌드와 실행

저장소 루트에서 독립 빌드:

```bash
cmake -S 02_version_management -B 02_version_management/build
cmake --build 02_version_management/build
./02_version_management/build/ota_02_version_management
```

전체 빌드 후 실행:

```bash
./build/02_version_management/ota_02_version_management
```

`include/`는 공개 헤더, `src/`는 구현, `tests/`는 단위 테스트용입니다.
테스트를 추가할 때 `tests/CMakeLists.txt`에 테스트 타깃과 `add_test()`를 정의하세요.
루트 README의 예제를 참고하세요. 현재 등록된 단위 테스트는 없습니다.
