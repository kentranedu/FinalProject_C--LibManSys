// LibrarySystem.h
#pragma once
#include <vector>
#include <memory>
#include <string>
#include "LibraryItem.h"
#include "LibraryPatron.h"
#include "Transaction.h"
#include "LibraryException.h"
#include "Reservation.h"

class LibrarySystem {
    std::vector<std::unique_ptr<LibraryItem>> items;
    std::vector<std::unique_ptr<LibraryPatron>> patrons;
    std::vector<std::shared_ptr<Transaction>> transactions;
    std::vector<std::unique_ptr<Reservation>> reservations;
public:
    void addItem(std::unique_ptr<LibraryItem> item);
    void addPatron(std::unique_ptr<LibraryPatron> patron);
    LibraryItem* findItem(const std::string& id);
    LibraryPatron* findPatron(const std::string& patronId);
    void checkoutItem(const std::string& itemId, const std::string& patronId);
    void returnItem(const std::string& itemId, const std::string& patronId);
    const std::vector<std::shared_ptr<Transaction>>& getTransactions() const;

    // Reservation logic
    void reserveItem(const std::string& itemId, const std::string& patronId);
    void fulfillReservation(const std::string& reservationId);
    std::vector<Reservation*> getReservationsForPatron(const std::string& patronId) const;

    // Overdue logic (simple: check if item is overdue based on a fixed period)
    bool isItemOverdue(const std::string& itemId, int maxDays = 14) const;

    // Reporting features
    std::vector<LibraryItem*> listOverdueItems(int maxDays = 14) const;
    std::vector<const Transaction*> getPatronTransactionHistory(const std::string& patronId) const;
    std::vector<const Reservation*> listAllReservations() const;
};
