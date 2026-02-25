// LibraryPatron.h
#pragma once
#include <string>

class LibraryPatron {
protected:
    std::string patronId;
    std::string name;
    int maxBorrowLimit;
public:
    LibraryPatron(const std::string& patronId, const std::string& name, int maxBorrowLimit);
    virtual ~LibraryPatron() = default;
    virtual std::string getType() const = 0;
    std::string getPatronId() const;
    std::string getName() const;
    int getMaxBorrowLimit() const;
};

class StudentPatron : public LibraryPatron {
public:
    StudentPatron(const std::string& patronId, const std::string& name);
    std::string getType() const override;
};

class FacultyPatron : public LibraryPatron {
public:
    FacultyPatron(const std::string& patronId, const std::string& name);
    std::string getType() const override;
};
