#define CATCH_CONFIG_RUNNER

#include "catch.hpp"
#include "Student.h"
#include "StudentRegistry.h"
#include "StudentExceptions.h"
#include "ConsoleApplication.h"
#include "AcademicGroup.h"
#include "GroupExceptions.h"
#include "Teacher.h"
#include "TeacherExceptions.h"

#include <limits>
#include <sstream>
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

TEST_CASE("Console runs a complete student workflow", "[console]") {
    StudentRegistry registry;
    std::istringstream input(
        "1\n10\nIvanova\nAnna\n2006-04-12\n2024\n"
        "2\n3\n10\n4\n10\n2026-04-12\n0\n"
    );
    std::ostringstream output;
    ConsoleApplication application(registry, input, output);

    application.run();

    REQUIRE(registry.getStudents().size() == 1);
    REQUIRE(registry.findStudentById(10).getFirstName() == "Anna");
    REQUIRE(output.str().find("Student registered successfully.") != std::string::npos);
    REQUIRE(output.str().find("Registered students: 1") != std::string::npos);
    REQUIRE(output.str().find("ID: 10") != std::string::npos);
    REQUIRE(output.str().find("Role: Student") != std::string::npos);
    REQUIRE(output.str().find("Age: 20") != std::string::npos);
    REQUIRE(output.str().find("Goodbye!") != std::string::npos);
}

TEST_CASE("Console lists an empty registry and handles unknown options", "[console]") {
    StudentRegistry registry;
    std::istringstream input("2\n9\n0\n");
    std::ostringstream output;
    ConsoleApplication application(registry, input, output);

    application.run();

    REQUIRE(output.str().find("No students registered.") != std::string::npos);
    REQUIRE(output.str().find("Unknown menu option.") != std::string::npos);
    REQUIRE(output.str().find("Goodbye!") != std::string::npos);
}

TEST_CASE("Console retries invalid integer input", "[console]") {
    StudentRegistry registry;
    std::istringstream input("abc\n2147483648\n1x\n0\n");
    std::ostringstream output;
    ConsoleApplication application(registry, input, output);

    application.run();

    const std::string message = "Please enter a valid integer.";
    const auto firstError = output.str().find(message);
    REQUIRE(firstError != std::string::npos);

    const auto secondError = output.str().find(
        message, firstError + message.size()
    );
    REQUIRE(secondError != std::string::npos);
    REQUIRE(
        output.str().find(message, secondError + message.size())
        != std::string::npos
    );
    REQUIRE(output.str().find("Student ID:") == std::string::npos);
    REQUIRE(registry.getStudents().empty());
    REQUIRE(output.str().find("Goodbye!") != std::string::npos);
}

TEST_CASE("Console reports duplicate IDs and preserves the registered student", "[console]") {
    StudentRegistry registry;
    registry.registerStudent(
        Student(1, "Ivanova", "Anna", "2006-04-12", 2024)
    );
    std::istringstream input(
        "1\n1\nPetrov\nIvan\n2005-09-23\n2023\n0\n"
    );
    std::ostringstream output;
    ConsoleApplication application(registry, input, output);

    application.run();

    REQUIRE(registry.getStudents().size() == 1);
    REQUIRE(registry.findStudentById(1).getFirstName() == "Anna");
    REQUIRE(
        output.str().find("Error: Student with ID 1 already exists.")
        != std::string::npos
    );
    REQUIRE(output.str().find("Goodbye!") != std::string::npos);
}

TEST_CASE("Console reports a missing student and returns to the menu", "[console]") {
    StudentRegistry registry;
    std::istringstream input("3\n99\n0\n");
    std::ostringstream output;
    ConsoleApplication application(registry, input, output);

    application.run();

    REQUIRE(
        output.str().find("Error: Student with ID 99 was not found.")
        != std::string::npos
    );
    REQUIRE(output.str().find("Goodbye!") != std::string::npos);
}

TEST_CASE("Console validates dates before printing the age", "[console]") {
    StudentRegistry registry;
    registry.registerStudent(
        Student(1, "Ivanova", "Anna", "2006-04-12", 2024)
    );
    std::istringstream input("4\n1\n2026-02-30\n0\n");
    std::ostringstream output;
    ConsoleApplication application(registry, input, output);

    application.run();

    REQUIRE(
        output.str().find(
            "Error: Invalid reference date. Expected YYYY-MM-DD."
        ) != std::string::npos
    );
    REQUIRE(output.str().find("Age:") == std::string::npos);
    REQUIRE(output.str().find("Goodbye!")
        != std::string::npos);
}

TEST_CASE("Console rejects invalid student data without registering a student", "[console]") {
    StudentRegistry registry;
    std::istringstream input(
        "1\n1\nIvanova\nAnna\n2006-02-30\n2024\n0\n"
    );
    std::ostringstream output;
    ConsoleApplication application(registry, input, output);

    application.run();

    REQUIRE(registry.getStudents().empty());
    REQUIRE(
        output.str().find(
            "Error: Invalid birth date. Expected YYYY-MM-DD."
        ) != std::string::npos
    );
    REQUIRE(output.str().find("Goodbye!") != std::string::npos);
}

TEST_CASE("Console handles input ending during student registration", "[console]") {
    StudentRegistry registry;
    std::istringstream input("1\n1\nIvanova\n");
    std::ostringstream output;
    ConsoleApplication application(registry, input, output);

    application.run();

    REQUIRE(registry.getStudents().empty());
    REQUIRE(
        output.str().find("Student registered successfully.")
        == std::string::npos
    );
    REQUIRE(output.str().find("Goodbye!") != std::string::npos);
}

TEST_CASE("Console handles input ending at the menu", "[console]") {
    StudentRegistry registry;
    std::istringstream input("");
    std::ostringstream output;
    ConsoleApplication application(registry, input, output);

    application.run();

    REQUIRE(registry.getStudents().empty());
    REQUIRE(output.str().find("Goodbye!") != std::string::npos);
}

TEST_CASE("Academic group starts empty with its configured capacity", "[group]") {
    AcademicGroup group("CS-24-1", 2);

    REQUIRE(group.getCode() == "CS-24-1");
    REQUIRE(group.getCapacity() == 2);
    REQUIRE(group.getStudentIds().empty());
    REQUIRE(group.hasVacancy());
}

TEST_CASE("Academic group rejects invalid settings", "[group]") {
    REQUIRE_THROWS_AS(AcademicGroup("", 2), std::invalid_argument);
    REQUIRE_THROWS_AS(AcademicGroup(" \t", 2), std::invalid_argument);
    REQUIRE_THROWS_AS(AcademicGroup("CS-24-1", 0), std::invalid_argument);
    REQUIRE_THROWS_AS(AcademicGroup("CS-24-1", -1), std::invalid_argument);
}

TEST_CASE("Academic group stores the ID of an added student", "[group]") {
    AcademicGroup group("CS-24-1", 2);
    Student student(10, "Ivanova", "Anna", "2006-04-12", 2024);

    group.addStudent(student);

    REQUIRE(group.getStudentIds().size() == 1);
    REQUIRE(group.getStudentIds().front() == 10);
    REQUIRE(group.hasStudent(10));
    REQUIRE_FALSE(group.hasStudent(20));
    REQUIRE(group.hasVacancy());
}

TEST_CASE("Academic group rejects duplicate IDs even when full", "[group]") {
    AcademicGroup group("CS-24-1", 1);
    Student first(10, "Ivanova", "Anna", "2006-04-12", 2024);
    Student sameId(10, "Petrov", "Ivan", "2005-09-23", 2023);
    group.addStudent(first);

    REQUIRE_THROWS_AS(
        group.addStudent(sameId),
        StudentAlreadyInGroupException
    );

    REQUIRE(group.getStudentIds().size() == 1);
    REQUIRE(group.getStudentIds().front() == 10);
}

TEST_CASE("Academic group rejects students beyond its capacity", "[group]") {
    AcademicGroup group("CS-24-1", 1);
    Student first(10, "Ivanova", "Anna", "2006-04-12", 2024);
    Student second(20, "Petrov", "Ivan", "2005-09-23", 2023);
    group.addStudent(first);

    REQUIRE_FALSE(group.hasVacancy());

    REQUIRE_THROWS_AS(
        group.addStudent(second),
        GroupCapacityExceededException
    );

    REQUIRE(group.getStudentIds().size() == 1);
    REQUIRE(group.hasStudent(10));
    REQUIRE_FALSE(group.hasStudent(20));
}

TEST_CASE("Academic group reuses a place after removing a student", "[group]") {
    AcademicGroup group("CS-24-1", 1);
    Student first(10, "Ivanova", "Anna", "2006-04-12", 2024);
    Student second(20, "Petrov", "Ivan", "2005-09-23", 2023);
    group.addStudent(first);

    group.removeStudent(10);

    REQUIRE(group.getStudentIds().empty());
    REQUIRE(group.hasVacancy());

    group.addStudent(second);

    REQUIRE(group.hasStudent(20));
    REQUIRE_FALSE(group.hasStudent(10));
    REQUIRE_FALSE(group.hasVacancy());
}

TEST_CASE("Academic group removes only the selected student", "[group]") {
    AcademicGroup group("CS-24-1", 3);

    group.addStudent(Student(10, "Ivanova", "Anna", "2006-04-12", 2024));
    group.addStudent(Student(20, "Petrov", "Ivan", "2005-09-23", 2023));
    group.addStudent(Student(30, "Sidorov", "Oleg", "2005-06-10", 2023));

    group.removeStudent(20);

    REQUIRE(group.getStudentIds().size() == 2);
    REQUIRE(group.hasStudent(10));
    REQUIRE_FALSE(group.hasStudent(20));
    REQUIRE(group.hasStudent(30));
}

TEST_CASE("Academic group reports removal of a missing member", "[group]") {
    AcademicGroup group("CS-24-1", 2);
    group.addStudent(Student(10, "Ivanova", "Anna", "2006-04-12", 2024));

    REQUIRE_THROWS_AS(
        group.removeStudent(99),
        StudentNotInGroupException
    );

    REQUIRE_THROWS_WITH(
        group.removeStudent(99),
        "Student with ID 99 is not in group CS-24-1."
    );

    REQUIRE(group.getStudentIds().size() == 1);
    REQUIRE(group.hasStudent(10));
}

TEST_CASE("Registry creates and finds academic groups", "[registry][group]") {
    StudentRegistry registry;
    REQUIRE(registry.getGroups().empty());

    registry.createGroup("CS-A", 2);

    REQUIRE(registry.getGroups().size() == 1);
    REQUIRE(registry.findGroupByCode("CS-A").getCapacity() == 2);

    REQUIRE_THROWS_AS(
        registry.findGroupByCode("missing"),
        GroupNotFoundException
    );
}

TEST_CASE("Registry preserves groups after duplicate or invalid creation", "[registry][group]") {
    StudentRegistry registry;
    registry.createGroup("CS-A", 2);

    REQUIRE_THROWS_AS(
        registry.createGroup("CS-A", 99),
        DuplicateGroupException
    );

    REQUIRE_THROWS_AS(
        registry.createGroup("CS-B", 0),
        std::invalid_argument
    );

    REQUIRE(registry.getGroups().size() == 1);
    REQUIRE(registry.findGroupByCode("CS-A").getCapacity() == 2);

    REQUIRE_THROWS_AS(
        registry.findGroupByCode("CS-B"),
        GroupNotFoundException
    );
}

TEST_CASE("Registry assigns only registered students", "[registry][group]") {
    StudentRegistry registry;
    registry.createGroup("CS-A", 2);

    REQUIRE_THROWS_AS(
        registry.assignStudentToGroup(99, "CS-A"),
        StudentNotFoundException
    );

    REQUIRE(registry.findGroupByCode("CS-A").getStudentIds().empty());
}

TEST_CASE("Registry permits only one current group per student", "[registry][group]") {
    StudentRegistry registry;
    registry.registerStudent(
        Student(10, "Ivanova", "Anna", "2006-04-12", 2024)
    );

    registry.createGroup("CS-A", 2);
    registry.createGroup("CS-B", 2);
    registry.assignStudentToGroup(10, "CS-A");

    REQUIRE(registry.findGroupByCode("CS-A").hasStudent(10));

    REQUIRE_THROWS_AS(
        registry.assignStudentToGroup(10, "CS-B"),
        StudentAlreadyInGroupException
    );

    REQUIRE_THROWS_AS(
        registry.assignStudentToGroup(10, "CS-A"),
        StudentAlreadyInGroupException
    );

    REQUIRE(registry.findGroupByCode("CS-A").getStudentIds().size() == 1);
    REQUIRE(registry.findGroupByCode("CS-B").getStudentIds().empty());
}

TEST_CASE("Registry rejects assignment to an unknown group", "[registry][group]") {
    StudentRegistry registry;
    registry.registerStudent(
        Student(10, "Ivanova", "Anna", "2006-04-12", 2024)
    );
    registry.createGroup("CS-A", 2);

    REQUIRE_THROWS_AS(
        registry.assignStudentToGroup(10, "missing"),
        GroupNotFoundException
    );

    REQUIRE(registry.findGroupByCode("CS-A").getStudentIds().empty());
}

TEST_CASE("Registry preserves membership when a group is full", "[registry][group]") {
    StudentRegistry registry;
    registry.registerStudent(
        Student(10, "Ivanova", "Anna", "2006-04-12", 2024)
    );
    registry.registerStudent(
        Student(20, "Petrov", "Ivan", "2005-09-23", 2023)
    );

    registry.createGroup("CS-A", 1);
    registry.assignStudentToGroup(10, "CS-A");

    REQUIRE_THROWS_AS(
        registry.assignStudentToGroup(20, "CS-A"),
        GroupCapacityExceededException
    );

    REQUIRE(registry.findGroupByCode("CS-A").getStudentIds().size() == 1);
    REQUIRE(registry.findGroupByCode("CS-A").hasStudent(10));
    REQUIRE_FALSE(registry.findGroupByCode("CS-A").hasStudent(20));

    registry.createGroup("CS-B", 1);
    registry.assignStudentToGroup(20, "CS-B");

    REQUIRE(registry.findGroupByCode("CS-B").hasStudent(20));
}

TEST_CASE("Registry preserves group membership as its collections grow", "[registry][group]") {
    StudentRegistry registry;
    registry.registerStudent(
        Student(1, "Ivanova", "Anna", "2006-04-12", 2024)
    );
    registry.createGroup("CS-A", 1);
    registry.assignStudentToGroup(1, "CS-A");

    for (int id = 2; id <= 40; ++id) {
        registry.registerStudent(
            Student(id, "Petrov", "Ivan", "2005-09-23", 2023)
        );
        registry.createGroup("CS-" + std::to_string(id), 1);
    }

    REQUIRE(registry.findGroupByCode("CS-A").hasStudent(1));
    REQUIRE(registry.findStudentById(1).getFirstName() ==
        "Anna");
}

TEST_CASE("Console creates a group and shows its assigned students", "[console][group]") {
    StudentRegistry registry;
    registry.registerStudent(
        Student(10, "Ivanova", "Anna", "2006-04-12", 2024)
    );

    std::istringstream input(
        "5\nCS-A\n2\n6\n10\nCS-A\n7\nCS-A\n0\n"
    );
    std::ostringstream output;
    ConsoleApplication application(registry, input, output);

    application.run();

    REQUIRE(registry.findGroupByCode("CS-A").hasStudent(10));
    REQUIRE(output.str().find("Group created successfully.") != std::string::npos);
    REQUIRE(output.str().find("Student assigned to group successfully.") != std::string::npos);
    REQUIRE(output.str().find("Group: CS-A | Students: 1/2") != std::string::npos);
    REQUIRE(output.str().find("ID: 10") != std::string::npos);
    REQUIRE(output.str().find("Goodbye!") != std::string::npos);
}

TEST_CASE("Console shows an empty group", "[console][group]") {
    StudentRegistry registry;
    std::istringstream input("5\nCS-A\n2\n7\nCS-A\n0\n");
    std::ostringstream output;
    ConsoleApplication application(registry, input, output);

    application.run();

    REQUIRE(output.str().find("No students in this group.") != std::string::npos);
    REQUIRE(output.str().find("Goodbye!") != std::string::npos);
}

TEST_CASE("Console reports group errors and continues running", "[console][group]") {
    StudentRegistry registry;
    registry.createGroup("CS-A", 1);

    std::istringstream input(
        "6\n99\nCS-A\n7\nmissing\n5\nCS-A\n2\n0\n"
    );
    std::ostringstream output;
    ConsoleApplication application(registry, input, output);

    application.run();

    REQUIRE(output.str().find("Error: Student with ID 99 was not found.") != std::string::npos);
    REQUIRE(output.str().find("Error: Group missing was not found.") != std::string::npos);
    REQUIRE(output.str().find("Error: Group CS-A already exists.") != std::string::npos);
    REQUIRE(registry.findGroupByCode("CS-A").getCapacity() == 1);
    REQUIRE(registry.findGroupByCode("CS-A").getStudentIds().empty());
    REQUIRE(output.str().find("Goodbye!") != std::string::npos);
}

TEST_CASE("Console handles input ending during group commands", "[console][group]") {
    const std::string inputs[] = {
        "5\n", "5\nCS-A\n", "6\n", "6\n1\n", "7\n"
    };

    for (const std::string& script : inputs) {
        INFO("Input script: " << script);

        StudentRegistry registry;
        std::istringstream input(script);
        std::ostringstream output;
        ConsoleApplication application(registry, input, output);

        application.run();

        REQUIRE(registry.getGroups().empty());
        REQUIRE(output.str().find("Goodbye!") != std::string::npos);
    }
}
TEST_CASE("Teacher stores its data and starts with no assigned hours", "[teacher]") {
    Teacher teacher(1, "Petrov", "Ivan", "1990-05-20", "Mathematics", 20);

    REQUIRE(teacher.getId() == 1);
    REQUIRE(teacher.getSpecialization() == "Mathematics");
    REQUIRE(teacher.getMaxWeeklyHours() == 20);
    REQUIRE(teacher.getAssignedWeeklyHours() == 0);
    REQUIRE(teacher.getAvailableWeeklyHours() == 20);
    REQUIRE(teacher.getFirstName() == "Ivan");
    REQUIRE(teacher.getRole() == "Teacher");
}

TEST_CASE("Teacher rejects invalid settings", "[teacher]") {
    REQUIRE_THROWS_AS(
        Teacher(0, "Petrov", "Ivan", "1990-05-20", "Mathematics", 20),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Teacher(-1, "Petrov", "Ivan", "1990-05-20", "Mathematics", 20),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Teacher(1, "Petrov", "Ivan", "1990-05-20", "", 20),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Teacher(1, "Petrov", "Ivan", "1990-05-20", " \t", 20),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Teacher(1, "Petrov", "Ivan", "1990-05-20", "Mathematics", 0),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        Teacher(1, "Petrov", "Ivan", "1990-05-20", "Mathematics", -1),
        std::invalid_argument
    );
}

TEST_CASE("Teacher accumulates assigned teaching hours", "[teacher]") {
    Teacher teacher(1, "Petrov", "Ivan", "1990-05-20", "Mathematics", 20);

    teacher.assignTeachingHours(8);
    teacher.assignTeachingHours(4);

    REQUIRE(teacher.getAssignedWeeklyHours() == 12);
    REQUIRE(teacher.getAvailableWeeklyHours() == 8);
}

TEST_CASE("Teacher rejects non-positive assignments without changing its load", "[teacher]") {
    Teacher teacher(1, "Petrov", "Ivan", "1990-05-20", "Mathematics", 20);
    teacher.assignTeachingHours(8);

    REQUIRE_THROWS_AS(
        teacher.assignTeachingHours(0), std::invalid_argument
    );
    REQUIRE_THROWS_AS(
        teacher.assignTeachingHours(-1), std::invalid_argument
    );

    REQUIRE(teacher.getAssignedWeeklyHours() == 8);
    REQUIRE(teacher.getAvailableWeeklyHours() == 12);
}

TEST_CASE("Teacher rejects excessive loads without changing its assigned hours", "[teacher]") {
    Teacher teacher(1, "Petrov", "Ivan", "1990-05-20", "Mathematics", 20);
    teacher.assignTeachingHours(18);

    REQUIRE_THROWS_AS(
        teacher.assignTeachingHours(3),
        TeachingLoadExceededException
    );

    REQUIRE_THROWS_AS(
        teacher.assignTeachingHours(std::numeric_limits<int>::max()),
        TeachingLoadExceededException
    );

    REQUIRE(teacher.getAssignedWeeklyHours() == 18);
    REQUIRE(teacher.getAvailableWeeklyHours() == 2);
}

TEST_CASE("Teacher releases hours and can reuse its full capacity", "[teacher]") {
    Teacher teacher(1, "Petrov", "Ivan", "1990-05-20", "Mathematics", 20);
    teacher.assignTeachingHours(12);

    teacher.releaseTeachingHours(5);

    REQUIRE(teacher.getAssignedWeeklyHours() == 7);
    REQUIRE(teacher.getAvailableWeeklyHours() == 13);

    teacher.releaseTeachingHours(7);

    REQUIRE(teacher.getAssignedWeeklyHours() == 0);
    REQUIRE(teacher.getAvailableWeeklyHours() == 20);

    teacher.assignTeachingHours(20);

    REQUIRE(teacher.getAssignedWeeklyHours() == 20);
    REQUIRE(teacher.getAvailableWeeklyHours() == 0);
}

TEST_CASE("Teacher rejects invalid releases without changing its load", "[teacher]") {
    Teacher teacher(1, "Petrov", "Ivan", "1990-05-20", "Mathematics", 20);
    teacher.assignTeachingHours(8);

    REQUIRE_THROWS_AS(
        teacher.releaseTeachingHours(0), std::invalid_argument
    );
    REQUIRE_THROWS_AS(
        teacher.releaseTeachingHours(-1), std::invalid_argument
    );
    REQUIRE_THROWS_AS(
        teacher.releaseTeachingHours(9), std::invalid_argument
    );

    REQUIRE(teacher.getAssignedWeeklyHours() == 8);
    REQUIRE(teacher.getAvailableWeeklyHours() == 12);
}

TEST_CASE("Person provides different roles for students and teachers", "[person][polymorphism]") {
Student student(10, "Ivanova", "Anna", "2006-04-12", 2024);
Teacher teacher(1, "Petrov", "Ivan", "1990-05-20", "Mathematics", 20);

const Person* people[] = { &student, &teacher };

REQUIRE(people[0]->getRole() == "Student");
REQUIRE(people[1]->getRole() == "Teacher");
REQUIRE(people[1]->getLastName() == "Petrov");
REQUIRE(people[1]->calculateAge("2026-05-19") == 35);
REQUIRE(people[1]->calculateAge("2026-05-20") == 36);
}

int main(int argc, char* argv[]) {
    return Catch::Session().run(argc, argv);
}