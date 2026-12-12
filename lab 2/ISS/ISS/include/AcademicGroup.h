#pragma once

#include "Student.h"

#include <string>
#include <vector>

class AcademicGroup {
private:
    std::string code_;
    int capacity_;
    std::vector<int> studentIds_;

public:
    AcademicGroup(const std::string& code, int capacity);

    const std::string& getCode() const;
    int getCapacity() const;
    const std::vector<int>& getStudentIds() const;

    bool hasStudent(int studentId) const;
    bool hasVacancy() const;

    void addStudent(const Student& student);
    void removeStudent(int studentId);
};
