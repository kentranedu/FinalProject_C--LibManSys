// main.cpp
#include <iostream>
#include "LibrarySystem.h"
#include "Book.h"
#include "Magazine.h"
#include "DVD.h"
#include "LibraryPatron.h"

int main() {
    LibrarySystem system;
    // Add items
    system.addItem(std::make_shared<Book>("B1", "C++ Primer", "Lippman", 1000));
    system.addItem(std::make_shared<Magazine>("M1", "Tech Monthly", 42));
    system.addItem(std::make_shared<DVD>("D1", "C++ Movie", 120));
    // Add patrons
    system.addPatron(std::make_shared<StudentPatron>("S1", "Alice"));
    system.addPatron(std::make_shared<FacultyPatron>("F1", "Dr. Bob"));
    // Checkout and return
    try {
        system.checkoutItem("B1", "S1");
        system.returnItem("B1", "S1");
    } catch (const LibraryException& ex) {
        std::cerr << "Error: " << ex.what() << std::endl;
    }
    // Print transactions
    for (const auto& tx : system.getTransactions()) {
        std::cout << tx->getType() << ": " << tx->getItem()->getTitle() << " by " << tx->getPatron()->getName() << std::endl;
    }
    return 0;
}
