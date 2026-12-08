cmake_minimum_required(VERSION 3.16)

project(StudentInformationSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Библиотека с логикой предметной области.
add_library(student_core
    ISS/ISS/src/Student.cpp
    ISS/ISS/src/Person.cpp
)

target_include_directories(student_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/ISS/ISS/include
)
add_executable(student_tests
    ISS/ISS/test/StudentTest.cpp
)

target_include_directories(student_tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/ISS/ISS/test
)

target_link_libraries(student_tests PRIVATE
    student_core
)

# Регистрация тестового запуска в CTest.
enable_testing()

add_test(
    NAME StudentTests
    COMMAND student_tests
)