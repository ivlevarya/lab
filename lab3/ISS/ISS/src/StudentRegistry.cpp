#include "StudentRegistry.h"
#include "StudentExceptions.h"
#include "GroupExceptions.h"

void StudentRegistry::registerStudent(const Student& student) {
    for (const Student& existingStudent : students_) {
        if (existingStudent.getId() == student.getId()) {
            throw DuplicateStudentException(student.getId());
        }
    }

    students_.push_back(student);
}

const Student& StudentRegistry::findStudentById(int studentId) const {
    for (const Student& student : students_) {
        if (student.getId() == studentId) {
            return student;
        }
    }

    throw StudentNotFoundException(studentId);
}

const std::vector<Student>& StudentRegistry::getStudents() const {
    return students_;
}

void StudentRegistry::createGroup(const std::string& code, int capacity) {
    for (const AcademicGroup& group : groups_) {
        if (group.getCode() == code) {
            throw DuplicateGroupException(code);
        }
    }

    groups_.emplace_back(code, capacity);
}

const AcademicGroup& StudentRegistry::findGroupByCode(
    const std::string& code
) const {
    for (const AcademicGroup& group : groups_) {
        if (group.getCode() == code) {
            return group;
        }
    }

    throw GroupNotFoundException(code);
}

AcademicGroup& StudentRegistry::findMutableGroupByCode(
    const std::string& code
) {
    for (AcademicGroup& group : groups_) {
        if (group.getCode() == code) {
            return group;
        }
    }

    throw GroupNotFoundException(code);
}

const std::vector<AcademicGroup>& StudentRegistry::getGroups() const {
    return groups_;
}

void StudentRegistry::assignStudentToGroup(
    int studentId,
    const std::string& groupCode
) {
    const Student& student = findStudentById(studentId);
    AcademicGroup& targetGroup = findMutableGroupByCode(groupCode);

    for (const AcademicGroup& group : groups_) {
        if (group.hasStudent(studentId)) {
            throw StudentAlreadyInGroupException(
                studentId, group.getCode()
            );
        }
    }

    targetGroup.addStudent(student);
}