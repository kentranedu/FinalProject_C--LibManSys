#pragma once
#include "LibraryItem.h"
#include <string>

class Book : public LibraryItem {
    std::string author;
    int pages;
public:
    Book(const std::string& id, const std::string& title, const std::string& author, int pages);
    std::string getType() const override;
    std::string getAuthor() const;
    int getPages() const;
};
