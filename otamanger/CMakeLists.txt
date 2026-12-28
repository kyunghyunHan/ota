# OTA Manager 학습용 독립 실행 파일을 빌드한다.
cmake_minimum_required(VERSION 3.16)
project(otamanger LANGUAGES CXX)

add_executable(ota_otamanger src/main.cpp)
target_include_directories(ota_otamanger PRIVATE include)
set_target_properties(ota_otamanger PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)
