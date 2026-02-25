/**
 * @file Transaction.h
 * @brief Transaction base and derived classes for library operations.
 */
#pragma once
#include <string>
#include <memory>
#include <ctime>
#include "LibraryItem.h"
#include "LibraryPatron.h"

/**
 * @brief Abstract base class for library transactions.
 */
class Transaction {
protected:
    std::string transactionId;
    std::shared_ptr<LibraryItem> item;
    std::shared_ptr<LibraryPatron> patron;
    std::time_t date;
public:
    /**
     * @brief Construct a new Transaction.
     */
    Transaction(const std::string& transactionId, std::shared_ptr<LibraryItem> item, std::shared_ptr<LibraryPatron> patron);
    /** @brief Virtual destructor. */
    virtual ~Transaction() = default;
    /** @brief Get the transaction type. */
    virtual std::string getType() const = 0;
    /** @brief Get the transaction ID. */
    std::string getTransactionId() const;
    /** @brief Get the item involved. */
    std::shared_ptr<LibraryItem> getItem() const;
    /** @brief Get the patron involved. */
    std::shared_ptr<LibraryPatron> getPatron() const;
    /** @brief Get the transaction date. */
    std::time_t getDate() const;
};

/**
 * @brief Checkout transaction.
 */
class CheckoutTransaction final : public Transaction {
public:
    /**
     * @brief Construct a new CheckoutTransaction.
     */
    explicit CheckoutTransaction(const std::string& transactionId, std::shared_ptr<LibraryItem> item, std::shared_ptr<LibraryPatron> patron);
    /** @brief Get the transaction type. */
    std::string getType() const override;
};

/**
 * @brief Return transaction.
 */
class ReturnTransaction final : public Transaction {
public:
    /**
     * @brief Construct a new ReturnTransaction.
     */
    explicit ReturnTransaction(const std::string& transactionId, std::shared_ptr<LibraryItem> item, std::shared_ptr<LibraryPatron> patron);
    /** @brief Get the transaction type. */
    std::string getType() const override;
};
