cmake_minimum_required(VERSION 3.16)

# 루트에 포함되거나 이 디렉터리만으로 독립 구성할 수 있습니다.
if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(ota_04_integrated_ab_management LANGUAGES CXX)
    include(CTest)
endif()

add_executable(ota_04_integrated_ab_management src/main.cpp)
target_compile_features(ota_04_integrated_ab_management PRIVATE cxx_std_17)
set_target_properties(ota_04_integrated_ab_management PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)
target_include_directories(ota_04_integrated_ab_management PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

# TODO: 구현 파일이 생기면 main.cpp와 분리된 라이브러리 타깃으로 추출하세요.
# tests/CMakeLists.txt를 작성하면 전체/독립 빌드 모두에서 테스트를 추가합니다.
if(BUILD_TESTING AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    add_subdirectory(tests)
endif()
