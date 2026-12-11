#define CATCH_CONFIG_RUNNER

#include "catch.hpp"
#include "Student.h"
#include "StudentRegistry.h"
#include "StudentExceptions.h"

#include <stdexcept>
#include <string>

TEST_CASE("Student stores valid data", "[student]") {
    Student student(1, "Ivanova", "Anna", "2006-04-12", 2024);

    REQUIRE(student.getId() == 1);
    REQUIRE(student.getLastName() == "Ivanova");
    REQUIRE(student.getFirstName() == "Anna");
    REQUIRE(student.getBirthDate() == "2006-04-12");
    REQUIRE(student.getAdmissionYear() == 2024);
}

TEST_CASE("Student rejects non-positive IDs", "[student]") {
    REQUIRE_THROWS_AS(
        Student(0, "Ivanova", "Anna", "2006-04-12", 2024),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Student(-1, "Ivanova", "Anna", "2006-04-12", 2024),
        std::invalid_argument
    );

    REQUIRE_THROWS_WITH(
        Student(0, "Ivanova", "Anna", "2006-04-12", 2024),
        "Student ID must be positive."
    );
}

TEST_CASE("Student rejects blank names", "[student]") {
    const std::string blankNames[] = { "", "   ", "\t\n" };

    for (const std::string& name : blankNames) {
        REQUIRE_THROWS_AS(
            Student(1, name, "Anna", "2006-04-12", 2024),
            std::invalid_argument
        );

        REQUIRE_THROWS_AS(
            Student(1, "Ivanova", name, "2006-04-12", 2024),
            std::invalid_argument
        );
    }
}

TEST_CASE("Student rejects invalid birth dates", "[student]") {
    const std::string invalidDates[] = {
        "",
        "2006/04/12",
        "2006-4-12",
        "200A-04-12",
        "0000-04-12",
        "2006-00-12",
        "2006-13-12",
        "2006-04-00",
        "2006-04-31",
        "2006-02-29",
        "1900-02-29"
    };

    for (const std::string& date : invalidDates) {
        INFO("Birth date: " << date);

        REQUIRE_THROWS_AS(
            Student(1, "Ivanova", "Anna", date, 2024),
            std::invalid_argument
        );
    }
}

TEST_CASE("Student accepts valid leap days", "[student]") {
    REQUIRE_NOTHROW(
        Student(1, "Ivanova", "Anna", "2000-02-29", 2020)
    );

    REQUIRE_NOTHROW(
        Student(2, "Petrov", "Ivan", "2004-02-29", 2022)
    );
}

TEST_CASE("Student rejects a future birth date", "[student]") {
    REQUIRE_THROWS_AS(
        Student(1, "Ivanova", "Anna", "9999-12-31", 2024),
        std::invalid_argument
    );
}

TEST_CASE("Student rejects invalid admission years", "[student]") {
   
    REQUIRE_THROWS_AS(
        Student(1, "Ivanova", "Anna", "2006-04-12", 2005),
        std::invalid_argument
    );


    REQUIRE_THROWS_AS(
        Student(1, "Ivanova", "Anna", "2006-04-12", 9999),
        std::invalid_argument
    );
}

TEST_CASE("Student calculates age around a birthday", "[student]") {
    Student student(1, "Ivanova", "Anna", "2006-04-12", 2024);

    REQUIRE(student.calculateAge("2026-04-11") == 19);
    REQUIRE(student.calculateAge("2026-04-12") == 20);
    REQUIRE(student.calculateAge("2026-04-13") == 20);

    REQUIRE(student.calculateAge("2006-04-12") == 0);
}

TEST_CASE("Student calculates age for a leap-day birthday", "[student]") {
    Student student(1, "Ivanova", "Anna", "2004-02-29", 2022);

    REQUIRE(student.calculateAge("2025-02-28") == 20);
    REQUIRE(student.calculateAge("2025-03-01") == 21);

    REQUIRE(student.calculateAge("2028-02-29") == 24);
}

TEST_CASE("Student rejects invalid reference dates", "[student]") {
    Student student(1, "Ivanova", "Anna", "2006-04-12", 2024);

    REQUIRE_THROWS_AS(
        student.calculateAge("incorrect"),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        student.calculateAge("2026-02-30"),
        std::invalid_argument
    );
}

TEST_CASE("Student rejects a reference date before birth", "[student]") {
    Student student(1, "Ivanova", "Anna", "2006-04-12", 2024);

    REQUIRE_THROWS_AS(
        student.calculateAge("2006-04-11"),
        std::invalid_argument
    );
}

TEST_CASE("Registry starts empty", "[registry]") {
    StudentRegistry registry;

    REQUIRE(registry.getStudents().empty());
}

TEST_CASE("Registry registers and finds students by ID", "[registry]") {
    StudentRegistry registry;

    registry.registerStudent(
        Student(10, "Ivanova", "Anna", "2006-04-12", 2024)
    );

    registry.registerStudent(
        Student(20, "Petrov", "Ivan", "2005-09-23", 2023)
    );

    REQUIRE(registry.getStudents().size() == 2);

    const Student& found = registry.findStudentById(20);

    REQUIRE(found.getId() == 20);
    REQUIRE(found.getLastName() == "Petrov");
    REQUIRE(found.getFirstName() == "Ivan");
}

TEST_CASE("Registry allows matching names with different IDs", "[registry]") {
    StudentRegistry registry;

    registry.registerStudent(
        Student(1, "Ivanova", "Anna", "2006-04-12", 2024)
    );

    registry.registerStudent(
        Student(2, "Ivanova", "Anna", "2005-09-23", 2023)
    );

    REQUIRE(registry.getStudents().size() == 2);
    REQUIRE(registry.findStudentById(1).getId() == 1);
    REQUIRE(registry.findStudentById(2).getId() == 2);
}

TEST_CASE("Registry rejects duplicate IDs without changing data", "[registry]") {
    StudentRegistry registry;

    registry.registerStudent(
        Student(1, "Ivanova", "Anna", "2006-04-12", 2024)
    );

    REQUIRE_THROWS_AS(
        registry.registerStudent(
            Student(1, "Petrov", "Ivan", "2005-09-23", 2023)
        ),
        DuplicateStudentException
    );

    REQUIRE(registry.getStudents().size() == 1);
    REQUIRE(registry.findStudentById(1).getLastName() == "Ivanova");
    REQUIRE(registry.findStudentById(1).getFirstName() == "Anna");
}

TEST_CASE("Registry reports a missing student", "[registry]") {
    StudentRegistry registry;

    registry.registerStudent(
        Student(1, "Ivanova", "Anna", "2006-04-12", 2024)
    );

    REQUIRE_THROWS_AS(
        registry.findStudentById(99),
        StudentNotFoundException
    );

    REQUIRE_THROWS_WITH(
        registry.findStudentById(99),
        "Student with ID 99 was not found."
    );
}

int main(int argc, char* argv[]) {
    return Catch::Session().run(argc, argv);
}