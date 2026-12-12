#include "ConsoleApplication.h"

#include <exception>
#include <istream>
#include <ostream>
#include <sstream>

ConsoleApplication::ConsoleApplication(
    StudentRegistry& registry,
    std::istream& input,
    std::ostream& output
)
    : registry_(registry), input_(input), output_(output) {
}

void ConsoleApplication::printMenu() const {
    output_ << "\nStudent Information System\n"
            << "1. Register student\n"
            << "2. List students\n"
            << "3. Find student by ID\n"
            << "4. Calculate student age\n"
            << "5. Create group\n"
            << "6. Assign student to group\n"
            << "7. Show group students\n"
            << "0. Exit\n";
}

bool ConsoleApplication::readText(
    const std::string& prompt,
    std::string& value
) {
    output_ << prompt << std::flush;
    return static_cast<bool>(std::getline(input_, value));
}

bool ConsoleApplication::readInteger(const std::string& prompt, int& value) {
    std::string line;

    while (readText(prompt, line)) {
        std::istringstream parser(line);

        if (parser >> value) {
            parser >> std::ws;
            if (parser.eof()) {
                return true;
            }
        }

        output_ << "Please enter a valid integer.\n";
    }

    return false;
}

bool ConsoleApplication::registerStudent() {
    int id;
    int admissionYear;
    std::string lastName;
    std::string firstName;
    std::string birthDate;

    if (!readInteger("Student ID: ", id)
        || !readText("Last name: ", lastName)
        || !readText("First name: ", firstName)
        || !readText("Birth date (YYYY-MM-DD): ", birthDate)
        || !readInteger("Admission year: ", admissionYear)) {
        return false;
    }

    registry_.registerStudent(
        Student(id, lastName, firstName, birthDate, admissionYear)
    );

    output_ << "Student registered successfully.\n";
    return true;
}

void ConsoleApplication::printStudent(const Student& student) const {
    const Person& person = student;

    output_ << "ID: " << student.getId()
            << " | Last name: " << person.getLastName()
            << " | First name: " << person.getFirstName()
            << " | Birth date: " << person.getBirthDate()
            << " | Admission year: " << student.getAdmissionYear()
            << " | Role: " << person.getRole() << '\n';
}

void ConsoleApplication::listStudents() const {
    const auto& students = registry_.getStudents();

    if (students.empty()) {
        output_ << "No students registered.\n";
        return;
    }

    output_ << "Registered students: " << students.size() << '\n';
    for (const Student& student : students) {
        printStudent(student);
    }
}

bool ConsoleApplication::findStudent() {
    int id;
    if (!readInteger("Student ID: ", id)) {
        return false;
    }

    printStudent(registry_.findStudentById(id));
    return true;
}

bool ConsoleApplication::calculateAge() {
    int id;
    if (!readInteger("Student ID: ", id)) {
        return false;
    }

    const Student& student = registry_.findStudentById(id);
    std::string referenceDate;

    if (!readText("Reference date (YYYY-MM-DD): ", referenceDate)) {
        return false;
    }

    const int age = student.calculateAge(referenceDate);
    output_ << "Age: " << age << '\n';
    return true;
}

void ConsoleApplication::run() {
    bool running = true;

    while (running) {
        printMenu();

        int choice;
        if (!readInteger("Choice: ", choice)) {
            break;
        }

        try {
            switch (choice) {
            case 0:
                running = false;
                break;
            case 1:
                running = registerStudent();
                break;
            case 2:
                listStudents();
                break;
            case 3:
                running = findStudent();
                break;
            case 4:
                running = calculateAge();
                break;
            case 5:
                running = createGroup();
                break;
            case 6:
                running = assignStudentToGroup();
                break;
            case 7:
                running = showGroupStudents();
                break;
            default:
                output_ << "Unknown menu option.\n";
                break;
            }
        } catch (const std::exception& error) {
            output_ << "Error: " << error.what() << '\n';
        }
    }

    output_ << "Goodbye!\n";
}

bool ConsoleApplication::createGroup() {
    std::string code;
    int capacity;

    if (!readText("Group code: ", code)
        || !readInteger("Group capacity: ", capacity)) {
        return false;
    }

    registry_.createGroup(code, capacity);
    output_ << "Group created successfully.\n";
    return true;
}

bool ConsoleApplication::assignStudentToGroup() {
    int studentId;
    std::string groupCode;

    if (!readInteger("Student ID: ", studentId)
        || !readText("Group code: ", groupCode)) {
        return false;
    }

    registry_.assignStudentToGroup(studentId, groupCode);
    output_ << "Student assigned to group successfully.\n";
    return true;
}

bool ConsoleApplication::showGroupStudents() {
    std::string code;

    if (!readText("Group code: ", code)) {
        return false;
    }

    const AcademicGroup& group = registry_.findGroupByCode(code);

    output_ << "Group: " << group.getCode()
        << " | Students: " << group.getStudentIds().size()
        << '/' << group.getCapacity() << '\n';

    if (group.getStudentIds().empty()) {
        output_ << "No students in this group.\n";
        return true;
    }

    for (int studentId : group.getStudentIds()) {
        printStudent(registry_.findStudentById(studentId));
    }

    return true;
}
