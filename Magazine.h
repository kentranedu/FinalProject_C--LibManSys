#pragma once
#include "LibraryItem.h"

class Magazine : public LibraryItem {
    int issue;
public:
    Magazine(const std::string& id, const std::string& title, int issue);
    std::string getType() const override;
    int getIssue() const;
};
