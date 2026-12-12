#pragma once

#include "Person.h"

#include <string>

class Teacher : public Person {
private:
    int id_;
    std::string specialization_;
    int maxWeeklyHours_;
    int assignedWeeklyHours_;

public:
    Teacher(
        int id,
        const std::string& lastName,
        const std::string& firstName,
        const std::string& birthDate,
        const std::string& specialization,
        int maxWeeklyHours
    );

    int getId() const;
    const std::string& getSpecialization() const;
    int getMaxWeeklyHours() const;
    int getAssignedWeeklyHours() const;
    int getAvailableWeeklyHours() const;

    void assignTeachingHours(int hours);
    void releaseTeachingHours(int hours);

    std::string getRole() const override;
};
