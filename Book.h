#pragma once
#include "LibraryItem.h"
#include <string>

class Book final : public LibraryItem {
    std::string author;
    int pages;
public:
    explicit Book(const std::string& id, const std::string& title, const std::string& author, int pages);
    std::string getType() const override;
    std::string getAuthor() const;
    int getPages() const;
    std::unique_ptr<LibraryItem> clone() const override;
};
