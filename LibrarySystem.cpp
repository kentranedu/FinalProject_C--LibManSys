// LibrarySystem.cpp
#include "LibrarySystem.h"

void LibrarySystem::addItem(std::shared_ptr<LibraryItem> item) {
    items.push_back(item);
}

void LibrarySystem::addPatron(std::shared_ptr<LibraryPatron> patron) {
    patrons.push_back(patron);
}

std::shared_ptr<LibraryItem> LibrarySystem::findItem(const std::string& id) {
    for (auto& item : items) {
        if (item->getId() == id) return item;
    }
    throw ItemNotFoundException("Item not found: " + id);
}

std::shared_ptr<LibraryPatron> LibrarySystem::findPatron(const std::string& patronId) {
    for (auto& patron : patrons) {
        if (patron->getPatronId() == patronId) return patron;
    }
    throw PatronNotFoundException("Patron not found: " + patronId);
}

void LibrarySystem::checkoutItem(const std::string& itemId, const std::string& patronId) {
    auto item = findItem(itemId);
    auto patron = findPatron(patronId);
    if (item->isCheckedOut()) throw TransactionException("Item already checked out.");
    item->setCheckedOut(true);
    transactions.push_back(std::make_shared<CheckoutTransaction>("TX-" + itemId + "-" + patronId, item, patron));
}

void LibrarySystem::returnItem(const std::string& itemId, const std::string& patronId) {
    auto item = findItem(itemId);
    auto patron = findPatron(patronId);
    if (!item->isCheckedOut()) throw TransactionException("Item is not checked out.");
    item->setCheckedOut(false);
    transactions.push_back(std::make_shared<ReturnTransaction>("TX-RET-" + itemId + "-" + patronId, item, patron));
}

const std::vector<std::shared_ptr<Transaction>>& LibrarySystem::getTransactions() const {
    return transactions;
}
