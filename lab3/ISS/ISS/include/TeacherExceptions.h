#pragma once

#include <stdexcept>
#include <string>

class TeachingLoadExceededException : public std::runtime_error {
public:
    explicit TeachingLoadExceededException(int teacherId)
        : std::runtime_error(
            "Weekly teaching load limit exceeded for teacher with ID "
            + std::to_string(teacherId) + "."
        ) {
    }
};
