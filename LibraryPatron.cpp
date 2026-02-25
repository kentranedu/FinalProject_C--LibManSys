// LibraryPatron.cpp
#include "LibraryPatron.h"

LibraryPatron::LibraryPatron(const std::string& patronId, const std::string& name, int maxBorrowLimit)
    : patronId(patronId), name(name), maxBorrowLimit(maxBorrowLimit) {}
std::string LibraryPatron::getPatronId() const { return patronId; }
std::string LibraryPatron::getName() const { return name; }
int LibraryPatron::getMaxBorrowLimit() const { return maxBorrowLimit; }

StudentPatron::StudentPatron(const std::string& patronId, const std::string& name)
    : LibraryPatron(patronId, name, 5) {}
std::string StudentPatron::getType() const { return "Student"; }

FacultyPatron::FacultyPatron(const std::string& patronId, const std::string& name)
    : LibraryPatron(patronId, name, 10) {}
std::string FacultyPatron::getType() const { return "Faculty"; }
