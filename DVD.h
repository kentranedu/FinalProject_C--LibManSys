#pragma once
#include "LibraryItem.h"

class DVD : public LibraryItem {
    int duration;
public:
    DVD(const std::string& id, const std::string& title, int duration);
    std::string getType() const override;
    int getDuration() const;
};
