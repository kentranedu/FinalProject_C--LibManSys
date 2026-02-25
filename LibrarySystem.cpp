
// LibrarySystem.cpp
#include <vector>
#include "LibrarySystem.h"

std::vector<LibraryItem*> LibrarySystem::listOverdueItems(int maxDays) const {
    std::vector<LibraryItem*> overdue;
    for (const auto& item : items) {
        if (item->isCheckedOut() && isItemOverdue(item->getId(), maxDays)) {
            overdue.push_back(item.get());
        }
    }
    return overdue;
}

std::vector<const Transaction*> LibrarySystem::getPatronTransactionHistory(const std::string& patronId) const {
    std::vector<const Transaction*> history;
    for (const auto& tx : transactions) {
        if (tx->getPatron() && tx->getPatron()->getPatronId() == patronId) {
            history.push_back(tx.get());
        }
    }
    return history;
}

std::vector<const Reservation*> LibrarySystem::listAllReservations() const {
    std::vector<const Reservation*> all;
    for (const auto& res : reservations) {
        all.push_back(res.get());
    }
    return all;
}

void LibrarySystem::addItem(std::unique_ptr<LibraryItem> item) {
    items.push_back(std::move(item));
}

void LibrarySystem::addPatron(std::unique_ptr<LibraryPatron> patron) {
    patrons.push_back(std::move(patron));
}

LibraryItem* LibrarySystem::findItem(const std::string& id) {
    for (auto& item : items) {
        if (item->getId() == id) return item.get();
    }
    throw ItemNotFoundException("Item not found: " + id);
}

LibraryPatron* LibrarySystem::findPatron(const std::string& patronId) {
    for (auto& patron : patrons) {
        if (patron->getPatronId() == patronId) return patron.get();
    }
    throw PatronNotFoundException("Patron not found: " + patronId);
}

void LibrarySystem::checkoutItem(const std::string& itemId, const std::string& patronId) {
    auto* item = findItem(itemId);
    auto* patron = findPatron(patronId);
    if (item->isCheckedOut()) throw TransactionException("Item already checked out.");
    item->setCheckedOut(true);
    transactions.push_back(std::make_shared<CheckoutTransaction>("TX-" + itemId + "-" + patronId, std::shared_ptr<LibraryItem>(item, [](LibraryItem*){}), std::shared_ptr<LibraryPatron>(patron, [](LibraryPatron*){})));
}

void LibrarySystem::returnItem(const std::string& itemId, const std::string& patronId) {
    auto* item = findItem(itemId);
    auto* patron = findPatron(patronId);
    if (!item->isCheckedOut()) throw TransactionException("Item is not checked out.");
    item->setCheckedOut(false);
    transactions.push_back(std::make_shared<ReturnTransaction>("TX-RET-" + itemId + "-" + patronId, std::shared_ptr<LibraryItem>(item, [](LibraryItem*){}), std::shared_ptr<LibraryPatron>(patron, [](LibraryPatron*){})));
}

const std::vector<std::shared_ptr<Transaction>>& LibrarySystem::getTransactions() const {
    return transactions;
}

void LibrarySystem::reserveItem(const std::string& itemId, const std::string& patronId) {
    LibraryItem* item = findItem(itemId);
    LibraryPatron* patron = findPatron(patronId);
    // Only allow reservation if not already checked out
    if (item->isCheckedOut()) {
        throw ReservationException("Cannot reserve: item is checked out.");
    }
    // Create reservation (deep copy item/patron for reservation record)
    reservations.push_back(std::make_unique<Reservation>(
        "RES-" + itemId + "-" + patronId,
        item->clone(),
        patron->clone()
    ));
}

void LibrarySystem::fulfillReservation(const std::string& reservationId) {
    for (auto& res : reservations) {
        if (res->getReservationId() == reservationId) {
            res->fulfill();
            return;
        }
    }
    throw ReservationException("Reservation not found: " + reservationId);
}

std::vector<Reservation*> LibrarySystem::getReservationsForPatron(const std::string& patronId) const {
    std::vector<Reservation*> result;
    for (const auto& res : reservations) {
        if (res->getPatron() && res->getPatron()->getPatronId() == patronId) {
            result.push_back(res.get());
        }
    }
    return result;
}

bool LibrarySystem::isItemOverdue(const std::string& itemId, int maxDays) const {
    // Find the latest checkout transaction for this item
    std::time_t now = std::time(nullptr);
    for (auto it = transactions.rbegin(); it != transactions.rend(); ++it) {
        if ((*it)->getItem()->getId() == itemId && (*it)->getType() == "Checkout") {
            std::time_t checkoutTime = (*it)->getDate();
            double days = std::difftime(now, checkoutTime) / (60 * 60 * 24);
            return days > maxDays;
        }
    }
    return false;
}
