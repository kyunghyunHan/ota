# OTA Manager 학습 프로젝트 가이드

## 목표와 범위

- 현재 ota 저장소를 C++17 / CMake 기반 알고리즘 학습용으로 유지한다.
- Linux/macOS에서 실제 하드웨어 없이 Mock ECU로 학습한다.
- 01~22 모듈을 독립적으로 개발하고 23_integrated_ota_manager에서 통합한다.
- 사용자가 직접 구현할 수 있도록 현재는 최소 main과 TODO만 제공한다.
- 요청 없이 알고리즘을 완성하거나 외부 의존성을 추가하지 않는다.

## 구조와 빌드

- 각 모듈은 README.md, CMakeLists.txt, include/, src/main.cpp, tests/를 가진다.
- 실행 타깃 이름은 ota_<디렉터리 이름>이다.
- 기본 Make 빌드: make (01~23 순차 컴파일, 루트의 ota 실행 파일 하나만 유지)
- 모듈 실행: make 01-run ~ make 23-run (항상 해당 모듈을 -o ota로 다시 컴파일)
- CMake 전체 빌드는 별도 선택 사항: cmake -S . -B build && cmake --build build
- 독립 빌드: cmake -S <모듈> -B <모듈>/build
- 단위 테스트는 tests/CMakeLists.txt에서 add_test()로 등록한다.
- main을 제외한 구현을 라이브러리로 분리하여 테스트 및 23번 모듈과 공유한다.

## 변경 경계

- .git 및 Git 설정을 유지한다.
- 현재 저장소 외부와 실제 SDV-OTA-Platform 프로젝트는 수정하지 않는다.
- 학습용 파일과 임시 저장소만 사용하며 실제 ECU, 부팅 슬롯, 시스템 서비스를 조작하지 않는다.
- 각 README는 목적, 차량 내 역할, 순서, 자료구조, 구현 과제, 정상/실패 테스트, 체크리스트를 한국어로 유지한다.
