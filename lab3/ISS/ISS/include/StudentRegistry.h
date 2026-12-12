#pragma once

#include "Student.h"
#include "AcademicGroup.h"

#include <string>
#include <vector>

class StudentRegistry {
private:
    std::vector<Student> students_;
    std::vector<AcademicGroup> groups_;
    AcademicGroup& findMutableGroupByCode(const std::string& code);

public:
    void registerStudent(const Student& student);
    const Student& findStudentById(int studentId) const;
    const std::vector<Student>& getStudents() const;
    void createGroup(const std::string& code, int capacity);
    const AcademicGroup& findGroupByCode(const std::string& code) const;
    const std::vector<AcademicGroup>& getGroups() const;
    void assignStudentToGroup(int studentId, const std::string& groupCode);
};
