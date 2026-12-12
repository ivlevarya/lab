#include "Teacher.h"
#include "TeacherExceptions.h"

#include <stdexcept>

Teacher::Teacher(
    int id,
    const std::string& lastName,
    const std::string& firstName,
    const std::string& birthDate,
    const std::string& specialization,
    int maxWeeklyHours
)
    : Person(lastName, firstName, birthDate),
      id_(id),
      specialization_(specialization),
      maxWeeklyHours_(maxWeeklyHours),
      assignedWeeklyHours_(0) {

    if (id_ <= 0) {
        throw std::invalid_argument("Teacher ID must be positive.");
    }

    if (specialization_.find_first_not_of(" \t\n\r\f\v") == std::string::npos) {
        throw std::invalid_argument("Teacher specialization must not be blank.");
    }

    if (maxWeeklyHours_ <= 0) {
        throw std::invalid_argument("Maximum weekly hours must be positive.");
    }
}

int Teacher::getId() const {
    return id_;
}

const std::string& Teacher::getSpecialization() const {
    return specialization_;
}

int Teacher::getMaxWeeklyHours() const {
    return maxWeeklyHours_;
}

int Teacher::getAssignedWeeklyHours() const {
    return assignedWeeklyHours_;
}

int Teacher::getAvailableWeeklyHours() const {
    return maxWeeklyHours_ - assignedWeeklyHours_;
}

void Teacher::assignTeachingHours(int hours) {
    if (hours <= 0) {
        throw std::invalid_argument("Teaching hours must be positive.");
    }

    if (hours > getAvailableWeeklyHours()) {
        throw TeachingLoadExceededException(id_);
    }

    assignedWeeklyHours_ += hours;
}

void Teacher::releaseTeachingHours(int hours) {
    if (hours <= 0) {
        throw std::invalid_argument("Released hours must be positive.");
    }

    if (hours > assignedWeeklyHours_) {
        throw std::invalid_argument("Released hours cannot exceed assigned hours.");
    }

    assignedWeeklyHours_ -= hours;
}

std::string Teacher::getRole() const {
    return "Teacher";
}
