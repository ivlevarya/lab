#include "Person.h"

#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace {

bool isValidDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }

    for (std::size_t i = 0; i < date.size(); ++i) {
        if (i == 4 || i == 7) {
            continue;
        }

        if (date[i] < '0' || date[i] > '9') {
            return false;
        }
    }

    const int year = std::stoi(date.substr(0, 4));
    const int month = std::stoi(date.substr(5, 2));
    const int day = std::stoi(date.substr(8, 2));

    if (year < 1 || month < 1 || month > 12) {
        return false;
    }

    const bool leapYear =
        year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);

    const int daysInMonth[] = {
        31, leapYear ? 29 : 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    return day >= 1 && day <= daysInMonth[month - 1];
}

bool isBlank(const std::string& text) {
    return text.find_first_not_of(" \t\n\r\f\v") == std::string::npos;
}

} // namespace

Person::Person(
    const std::string& lastName,
    const std::string& firstName,
    const std::string& birthDate
)
    : lastName_(lastName),
      firstName_(firstName),
      birthDate_(birthDate) {

    if (isBlank(lastName_) || isBlank(firstName_)) {
        throw std::invalid_argument(
            "First name and last name must not be blank."
        );
    }

    if (!isValidDate(birthDate_)) {
        throw std::invalid_argument(
            "Invalid birth date. Expected YYYY-MM-DD."
        );
    }

    if (birthDate_ >= getCurrentDate()) {
        throw std::invalid_argument(
            "Birth date must be in the past."
        );
    }
}

std::string Person::getCurrentDate() {
    const std::time_t now = std::time(nullptr);
    const std::tm* localDate = std::localtime(&now);

    if (localDate == nullptr) {
        throw std::runtime_error("Failed to get the current date.");
    }

    std::ostringstream result;
    result << std::put_time(localDate, "%Y-%m-%d");

    return result.str();
}

const std::string& Person::getLastName() const {
    return lastName_;
}

const std::string& Person::getFirstName() const {
    return firstName_;
}

const std::string& Person::getBirthDate() const {
    return birthDate_;
}

int Person::calculateAge(const std::string& currentDate) const {
    if (!isValidDate(currentDate)) {
        throw std::invalid_argument(
            "Invalid reference date. Expected YYYY-MM-DD."
        );
    }

    if (currentDate < birthDate_) {
        throw std::invalid_argument(
            "Reference date must not be earlier than the birth date."
        );
    }

    const int birthYear = std::stoi(birthDate_.substr(0, 4));
    const int currentYear = std::stoi(currentDate.substr(0, 4));

    int age = currentYear - birthYear;

    if (currentDate.substr(5) < birthDate_.substr(5)) {
        --age;
    }

    return age;
}
