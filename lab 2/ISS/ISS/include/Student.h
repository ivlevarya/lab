#pragma once

#include "Person.h"

#include <string>

class Student : public Person {
private:
    int id_;
    int admissionYear_;

public:
    Student(
        int id,
        const std::string& lastName,
        const std::string& firstName,
        const std::string& birthDate,
        int admissionYear
    );

    int getId() const;
    int getAdmissionYear() const;

    std::string getRole() const override;
};
