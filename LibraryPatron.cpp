// LibraryPatron.cpp
#include <memory>
#include "LibraryPatron.h"

LibraryPatron::LibraryPatron(const std::string& patronId, const std::string& name, int maxBorrowLimit, const std::string& password, const std::string& email, const std::string& phone)
    : patronId(patronId), name(name), maxBorrowLimit(maxBorrowLimit), password(password), email(email), phone(phone) {}

std::string LibraryPatron::getPatronId() const { return patronId; }
std::string LibraryPatron::getName() const { return name; }
int LibraryPatron::getMaxBorrowLimit() const { return maxBorrowLimit; }
void LibraryPatron::setPassword(const std::string& pwd) { password = pwd; }
bool LibraryPatron::checkPassword(const std::string& pwd) const { return password == pwd; }
void LibraryPatron::updateProfile(const std::string& newName, const std::string& newEmail, const std::string& newPhone) {
    name = newName;
    email = newEmail;
    phone = newPhone;
}
std::string LibraryPatron::getEmail() const { return email; }
std::string LibraryPatron::getPhone() const { return phone; }

StudentPatron::StudentPatron(const std::string& patronId, const std::string& name, const std::string& password, const std::string& email, const std::string& phone)
    : LibraryPatron(patronId, name, 5, password, email, phone) {}
std::string StudentPatron::getType() const { return "Student"; }

std::unique_ptr<LibraryPatron> StudentPatron::clone() const {
    return std::make_unique<StudentPatron>(*this);
}

FacultyPatron::FacultyPatron(const std::string& patronId, const std::string& name, const std::string& password, const std::string& email, const std::string& phone)
    : LibraryPatron(patronId, name, 10, password, email, phone) {}
std::string FacultyPatron::getType() const { return "Faculty"; }

std::unique_ptr<LibraryPatron> FacultyPatron::clone() const {
    return std::make_unique<FacultyPatron>(*this);
}
