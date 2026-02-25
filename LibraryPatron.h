// LibraryPatron.h
#pragma once
#include <string>
#include <memory>

class LibraryPatron {
protected:
    std::string patronId;
    std::string name;
    int maxBorrowLimit;
    std::string password;
    std::string email;
    std::string phone;
public:
    LibraryPatron(const std::string& patronId, const std::string& name, int maxBorrowLimit, const std::string& password = "", const std::string& email = "", const std::string& phone = "");
    #pragma once

    /**
     * @file LibraryPatron.h
     * @brief Base class for library patrons and derived types.
     */

    virtual std::string getType() const = 0;
    /**
     * @brief Abstract base class for library patrons.
     */
    virtual std::unique_ptr<LibraryPatron> clone() const = 0;
    std::string getPatronId() const;
    std::string getName() const;
    int getMaxBorrowLimit() const;
    void setPassword(const std::string& pwd);
    bool checkPassword(const std::string& pwd) const;
    void updateProfile(const std::string& newName, const std::string& newEmail, const std::string& newPhone);
    std::string getEmail() const;
    std::string getPhone() const;
};

class StudentPatron final : public LibraryPatron {
public:
    explicit StudentPatron(const std::string& patronId, const std::string& name, const std::string& password = "", const std::string& email = "", const std::string& phone = "");
    std::string getType() const override;
    std::unique_ptr<LibraryPatron> clone() const override;
};

class FacultyPatron final : public LibraryPatron {
public:
    explicit FacultyPatron(const std::string& patronId, const std::string& name, const std::string& password = "", const std::string& email = "", const std::string& phone = "");
    std::string getType() const override;
    std::unique_ptr<LibraryPatron> clone() const override;
};
