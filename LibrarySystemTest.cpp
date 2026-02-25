// LibrarySystemTest.cpp
#include "LibrarySystem.h"
#include "Book.h"
#include "LibraryPatron.h"
#include <cassert>
#include <iostream>

#include "LibraryException.h"

void testAddAndFindItem() {
    LibrarySystem sys;
    auto book = std::make_unique<Book>("B2", "Test Book", "Author", 123);
    auto* bookPtr = book.get();
    sys.addItem(std::move(book));
    assert(sys.findItem("B2") == bookPtr);
}

void testAddAndFindPatron() {
    LibrarySystem sys;
    auto patron = std::make_unique<StudentPatron>("S2", "Test Student");
    auto* patronPtr = patron.get();
    sys.addPatron(std::move(patron));
    assert(sys.findPatron("S2") == patronPtr);
}

void testCheckoutAndReturn() {
    LibrarySystem sys;
    auto book = std::make_unique<Book>("B3", "Test Book 2", "Author", 321);
    auto* bookPtr = book.get();
    auto patron = std::make_unique<StudentPatron>("S3", "Student");
    auto* patronPtr = patron.get();
    sys.addItem(std::move(book));
    sys.addPatron(std::move(patron));
    sys.checkoutItem("B3", "S3");
    assert(bookPtr->isCheckedOut());
    sys.returnItem("B3", "S3");
    assert(!bookPtr->isCheckedOut());
}

void testReservationAndOverdue() {
    LibrarySystem sys;
    auto book = std::make_unique<Book>("B5", "Overdue Book", "Author", 100);
    auto* bookPtr = book.get();
    auto patron = std::make_unique<StudentPatron>("S5", "Student");
    auto* patronPtr = patron.get();
    sys.addItem(std::move(book));
    sys.addPatron(std::move(patron));
    sys.checkoutItem("B5", "S5");
    // Overdue logic: just check that the function runs and returns a vector (cannot simulate time passage)
    auto overdue = sys.listOverdueItems(0); // 0 days, so any checked out is overdue
    (void)overdue; // Suppress unused warning
    sys.returnItem("B5", "S5");
    // Reservation logic
    sys.reserveItem("B5", "S5");
    auto reservations = sys.listAllReservations();
    assert(!reservations.empty() && reservations[0]->getItem() && reservations[0]->getItem()->getId() == "B5");
}

void testPatronTransactionHistory() {
    LibrarySystem sys;
    auto book = std::make_unique<Book>("B6", "History Book", "Author", 200);
    auto* bookPtr = book.get();
    auto patron = std::make_unique<StudentPatron>("S6", "Student");
    auto* patronPtr = patron.get();
    sys.addItem(std::move(book));
    sys.addPatron(std::move(patron));
    sys.checkoutItem("B6", "S6");
    sys.returnItem("B6", "S6");
    auto history = sys.getPatronTransactionHistory("S6");
    assert(history.size() >= 2); // At least checkout and return
}

int main() {
    testAddAndFindItem();
    testAddAndFindPatron();
    testCheckoutAndReturn();
    testReservationAndOverdue();
    testPatronTransactionHistory();
    // Exception tests
    {
        LibrarySystem sys;
        try {
            sys.findItem("NOPE");
            assert(false && "Expected ItemNotFoundException");
        } catch (const ItemNotFoundException&) {}
        try {
            sys.findPatron("NOPE");
            assert(false && "Expected PatronNotFoundException");
        } catch (const PatronNotFoundException&) {}
    }
    {
        LibrarySystem sys;
        auto book = std::make_unique<Book>("B4", "Book", "A", 1);
        auto* bookPtr = book.get();
        auto patron = std::make_unique<StudentPatron>("S4", "P");
        auto* patronPtr = patron.get();
        sys.addItem(std::move(book));
        sys.addPatron(std::move(patron));
        sys.checkoutItem("B4", "S4");
        bool threw = false;
        try {
            sys.checkoutItem("B4", "S4");
        } catch (const TransactionException&) { threw = true; }
        assert(threw && "Expected TransactionException for double checkout");
        sys.returnItem("B4", "S4");
        threw = false;
        try {
            sys.returnItem("B4", "S4");
        } catch (const TransactionException&) { threw = true; }
        assert(threw && "Expected TransactionException for double return");
    }
    std::cout << "All tests passed!\n";
    return 0;
}
