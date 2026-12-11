#include "StudentRegistry.h"
#include "StudentExceptions.h"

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
