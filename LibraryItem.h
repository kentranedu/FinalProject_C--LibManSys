// LibraryItem.h
#pragma once
#include <string>
#include <memory>

class LibraryItem {
protected:
    std::string id;
    std::string title;
    bool checkedOut;
public:
    LibraryItem(const std::string& id, const std::string& title);
    virtual ~LibraryItem() = default;
    virtual std::string getType() const = 0;
    std::string getId() const;
    std::string getTitle() const;
    bool isCheckedOut() const;
    void setCheckedOut(bool status);
    virtual std::unique_ptr<LibraryItem> clone() const = 0;
};

// ...existing code...
