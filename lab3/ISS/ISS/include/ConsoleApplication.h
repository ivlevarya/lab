#pragma once

#include "StudentRegistry.h"

#include <iosfwd>
#include <string>

class ConsoleApplication {
private:
    StudentRegistry& registry_;
    std::istream& input_;
    std::ostream& output_;

    void printMenu() const;
    bool readText(const std::string& prompt, std::string& value);
    bool readInteger(const std::string& prompt, int& value);

    bool registerStudent();
    void listStudents() const;
    bool findStudent();
    bool calculateAge();
    void printStudent(const Student& student) const;
    bool createGroup();
    bool assignStudentToGroup();
    bool showGroupStudents();

public:
    ConsoleApplication(
        StudentRegistry& registry,
        std::istream& input,
        std::ostream& output
    );

    void run();
};
