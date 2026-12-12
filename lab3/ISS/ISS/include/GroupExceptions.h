#pragma once

#include <stdexcept>
#include <string>

class GroupCapacityExceededException : public std::runtime_error {
public:
    explicit GroupCapacityExceededException(const std::string& groupCode)
        : std::runtime_error(
            "Group " + groupCode + " has no available places."
        ) {
    }
};

class StudentAlreadyInGroupException : public std::runtime_error {
public:
    StudentAlreadyInGroupException(int studentId, const std::string& groupCode)
        : std::runtime_error(
            "Student with ID " + std::to_string(studentId)
            + " is already in group " + groupCode + "."
        ) {
    }
};

class StudentNotInGroupException : public std::runtime_error {
public:
    StudentNotInGroupException(int studentId, const std::string& groupCode)
        : std::runtime_error(
            "Student with ID " + std::to_string(studentId)
            + " is not in group " + groupCode + "."
        ) {
    }
};

class DuplicateGroupException : public std::runtime_error {
public:
    explicit DuplicateGroupException(const std::string& groupCode)
        : std::runtime_error("Group " + groupCode + " already exists.") {
    }
};

class GroupNotFoundException : public std::runtime_error {
public:
    explicit GroupNotFoundException(const std::string& groupCode)
        : std::runtime_error("Group " + groupCode + " was not found.") {
    }
};