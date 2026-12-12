#pragma once

#include <stdexcept>
#include <string>

class DuplicateStudentException : public std::runtime_error {
public:
    explicit DuplicateStudentException(int studentId)
        : std::runtime_error(
            "Student with ID " + std::to_string(studentId)
            + " already exists."
        ) {
    }
};

class StudentNotFoundException : public std::runtime_error {
public:
    explicit StudentNotFoundException(int studentId)
        : std::runtime_error(
            "Student with ID " + std::to_string(studentId)
            + " was not found."
        ) {
    }
};
