# 09_integrity_verification — 무결성 검증

> 현재 상태: 실행 골격만 제공됩니다. 아래 기능과 테스트는 직접 구현할 학습 과제입니다.

## 알고리즘의 목적

받은 이미지가 기대한 크기와 검증 결과를 충족하는지 확인한다.

## 실제 차량 OTA에서 담당하는 역할

손상되거나 신뢰할 수 없는 이미지를 설치 단계에서 차단한다.

## 동작 순서

1. 매니페스트의 기대 크기와 검증 메타데이터 입력
2. 수신 이미지 크기 확인
3. 검증 인터페이스 호출
4. 검증 성공만 설치 가능 상태로 전달

## 필요한 자료구조

- ExpectedImageMetadata
- VerificationResult
- MockVerifier 인터페이스

## 구현해야 할 기능

- 크기 일치 검사
- MockVerifier로 성공과 실패 주입
- 후속 실습에서 검증된 라이브러리의 해시 및 서명 검증 API 연결

## 정상 및 실패 테스트 시나리오

### 정상

- 크기 일치 및 검증 성공이면 설치 허용
- 빈 파일 허용 여부를 명시된 정책대로 평가

### 실패

- 크기 불일치 또는 검증 실패 시 설치 차단
- 파일 읽기 오류 및 검증 메타데이터 누락 처리

Mock ECU, 가상 시계, 메모리 저장소 등 필요한 대역만 직접 작성하고, 실제 하드웨어나 네트워크 없이 결과를 재현하세요.

## 구현 완료 체크리스트

- [ ] 크기 일치 검사
- [ ] MockVerifier로 성공과 실패 주입
- [ ] 후속 실습에서 검증된 라이브러리의 해시 및 서명 검증 API 연결
- [ ] 정상 및 실패 테스트 작성
- [ ] 경계값과 반복 실행 결과 확인
- [ ] 전체 빌드와 독립 빌드 성공
- [ ] 23번 통합 모듈에 제공할 인터페이스와 오류 계약 정리

## 빌드와 실행

저장소 루트에서 독립 빌드:

```bash
cmake -S 09_integrity_verification -B 09_integrity_verification/build
cmake --build 09_integrity_verification/build
./09_integrity_verification/build/ota_09_integrity_verification
```

전체 빌드 후 실행:

```bash
./build/09_integrity_verification/ota_09_integrity_verification
```

`include/`는 공개 헤더, `src/`는 구현, `tests/`는 단위 테스트용입니다.
테스트를 추가할 때 `tests/CMakeLists.txt`에 테스트 타깃과 `add_test()`를 정의하세요.
루트 README의 예제를 참고하세요. 현재 등록된 단위 테스트는 없습니다.
