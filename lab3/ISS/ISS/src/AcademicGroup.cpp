#include "AcademicGroup.h"
#include "GroupExceptions.h"

#include <algorithm>
#include <stdexcept>

AcademicGroup::AcademicGroup(const std::string& code, int capacity)
    : code_(code), capacity_(capacity) {
    if (code_.find_first_not_of(" \t\n\r\f\v") == std::string::npos) {
        throw std::invalid_argument("Group code must not be blank.");
    }

    if (capacity_ <= 0) {
        throw std::invalid_argument("Group capacity must be positive.");
    }
}

const std::string& AcademicGroup::getCode() const {
    return code_;
}

int AcademicGroup::getCapacity() const {
    return capacity_;
}

const std::vector<int>& AcademicGroup::getStudentIds() const {
    return studentIds_;
}

bool AcademicGroup::hasStudent(int studentId) const {
    return std::find(studentIds_.begin(), studentIds_.end(), studentId)
        != studentIds_.end();
}

bool AcademicGroup::hasVacancy() const {
    return studentIds_.size() < static_cast<std::size_t>(capacity_);
}

void AcademicGroup::addStudent(const Student& student) {
    const int studentId = student.getId();

    if (hasStudent(studentId)) {
        throw StudentAlreadyInGroupException(studentId, code_);
    }

    if (!hasVacancy()) {
        throw GroupCapacityExceededException(code_);
    }

    studentIds_.push_back(studentId);
}

void AcademicGroup::removeStudent(int studentId) {
    const auto position = std::find(
        studentIds_.begin(), studentIds_.end(), studentId
    );

    if (position == studentIds_.end()) {
        throw StudentNotInGroupException(studentId, code_);
    }

    studentIds_.erase(position);
}
