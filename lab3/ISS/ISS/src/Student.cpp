#include "Student.h"

#include <stdexcept>

Student::Student(
    int id,
    const std::string& lastName,
    const std::string& firstName,
    const std::string& birthDate,
    int admissionYear
)
    : Person(lastName, firstName, birthDate),
      id_(id),
      admissionYear_(admissionYear) {

    if (id_ <= 0) {
        throw std::invalid_argument(
            "Student ID must be positive."
        );
    }

    const int birthYear = std::stoi(getBirthDate().substr(0, 4));
    const int currentYear = std::stoi(getCurrentDate().substr(0, 4));

    if (admissionYear_ < birthYear || admissionYear_ > currentYear) {
        throw std::invalid_argument(
            "Admission year must be between the birth year and the current year."
        );
    }
}

int Student::getId() const {
    return id_;
}

int Student::getAdmissionYear() const {
    return admissionYear_;
}

std::string Student::getRole() const {
    return "Student";
}
