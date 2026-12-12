cmake_minimum_required(VERSION 3.16)

project(StudentInformationSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(student_core
    ISS/ISS/src/Person.cpp
    ISS/ISS/src/Student.cpp
    ISS/ISS/src/StudentRegistry.cpp
)

target_include_directories(student_core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/ISS/ISS/include"
)

add_executable(student_tests
    ISS/ISS/test/StudentTest.cpp
)

target_include_directories(student_tests PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/ISS/ISS/test"
)

target_link_libraries(student_tests PRIVATE
    student_core
)

enable_testing()

add_test(
    NAME StudentTests
    COMMAND student_tests
)
add_library(student_cli
    ISS/ISS/src/ConsoleApplication.cpp
)

target_link_libraries(student_cli PUBLIC
    student_core
)

add_executable(student_system
    ISS/ISS/src/main.cpp
)

target_link_libraries(student_system PRIVATE
    student_cli
)

target_link_libraries(student_tests PRIVATE
    student_cli
)

target_sources(student_core PRIVATE
    ISS/ISS/src/AcademicGroup.cpp
)

target_sources(student_core PRIVATE
    ISS/ISS/src/Teacher.cpp
)