#pragma once

#include "Student.h"

#include <vector>

class StudentRegistry {
private:
    std::vector<Student> students_;

public:
    void registerStudent(const Student& student);
    const Student& findStudentById(int studentId) const;
    const std::vector<Student>& getStudents() const;
};
