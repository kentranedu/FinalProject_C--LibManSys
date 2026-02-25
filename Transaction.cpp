// Transaction.cpp
#include "Transaction.h"
#include <ctime>

Transaction::Transaction(const std::string& transactionId, std::shared_ptr<LibraryItem> item, std::shared_ptr<LibraryPatron> patron)
    : transactionId(transactionId), item(item), patron(patron), date(std::time(nullptr)) {}
std::string Transaction::getTransactionId() const { return transactionId; }
std::shared_ptr<LibraryItem> Transaction::getItem() const { return item; }
std::shared_ptr<LibraryPatron> Transaction::getPatron() const { return patron; }
std::time_t Transaction::getDate() const { return date; }

CheckoutTransaction::CheckoutTransaction(const std::string& transactionId, std::shared_ptr<LibraryItem> item, std::shared_ptr<LibraryPatron> patron)
    : Transaction(transactionId, item, patron) {}
std::string CheckoutTransaction::getType() const { return "Checkout"; }

ReturnTransaction::ReturnTransaction(const std::string& transactionId, std::shared_ptr<LibraryItem> item, std::shared_ptr<LibraryPatron> patron)
    : Transaction(transactionId, item, patron) {}
std::string ReturnTransaction::getType() const { return "Return"; }
