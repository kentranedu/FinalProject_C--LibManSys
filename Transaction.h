// Transaction.h
#pragma once
#include <string>
#include <memory>
#include <ctime>
#include "LibraryItem.h"
#include "LibraryPatron.h"

class Transaction {
protected:
    std::string transactionId;
    std::shared_ptr<LibraryItem> item;
    std::shared_ptr<LibraryPatron> patron;
    std::time_t date;
public:
    Transaction(const std::string& transactionId, std::shared_ptr<LibraryItem> item, std::shared_ptr<LibraryPatron> patron);
    virtual ~Transaction() = default;
    virtual std::string getType() const = 0;
    std::string getTransactionId() const;
    std::shared_ptr<LibraryItem> getItem() const;
    std::shared_ptr<LibraryPatron> getPatron() const;
    std::time_t getDate() const;
};

class CheckoutTransaction : public Transaction {
public:
    CheckoutTransaction(const std::string& transactionId, std::shared_ptr<LibraryItem> item, std::shared_ptr<LibraryPatron> patron);
    std::string getType() const override;
};

class ReturnTransaction : public Transaction {
public:
    ReturnTransaction(const std::string& transactionId, std::shared_ptr<LibraryItem> item, std::shared_ptr<LibraryPatron> patron);
    std::string getType() const override;
};
