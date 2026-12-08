#pragma once

#include <string>

class Person {
private:
    std::string lastName_;
    std::string firstName_;
    std::string birthDate_;

protected:
    Person(
        const std::string& lastName,
        const std::string& firstName,
        const std::string& birthDate
    );

    static std::string getCurrentDate();

public:
    virtual ~Person() = default;

    const std::string& getLastName() const;
    const std::string& getFirstName() const;
    const std::string& getBirthDate() const;

    int calculateAge(const std::string& currentDate) const;

    virtual std::string getRole() const = 0;
};
