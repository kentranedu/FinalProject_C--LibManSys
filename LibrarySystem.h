// LibrarySystem.h
#pragma once
#include <vector>
#include <memory>
#include <string>
#include "LibraryItem.h"
#include "LibraryPatron.h"
#include "Transaction.h"
#include "LibraryException.h"

class LibrarySystem {
    std::vector<std::shared_ptr<LibraryItem>> items;
    std::vector<std::shared_ptr<LibraryPatron>> patrons;
    std::vector<std::shared_ptr<Transaction>> transactions;
public:
    void addItem(std::shared_ptr<LibraryItem> item);
    void addPatron(std::shared_ptr<LibraryPatron> patron);
    std::shared_ptr<LibraryItem> findItem(const std::string& id);
    std::shared_ptr<LibraryPatron> findPatron(const std::string& patronId);
    void checkoutItem(const std::string& itemId, const std::string& patronId);
    void returnItem(const std::string& itemId, const std::string& patronId);
    const std::vector<std::shared_ptr<Transaction>>& getTransactions() const;
};
