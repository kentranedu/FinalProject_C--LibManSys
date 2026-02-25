// LibrarySystemTest.cpp
#include "LibrarySystem.h"
#include "Book.h"
#include "LibraryPatron.h"
#include <cassert>
#include <iostream>

void testAddAndFindItem() {
    LibrarySystem sys;
    auto book = std::make_shared<Book>("B2", "Test Book", "Author", 123);
    sys.addItem(book);
    assert(sys.findItem("B2") == book);
}

void testAddAndFindPatron() {
    LibrarySystem sys;
    auto patron = std::make_shared<StudentPatron>("S2", "Test Student");
    sys.addPatron(patron);
    assert(sys.findPatron("S2") == patron);
}

void testCheckoutAndReturn() {
    LibrarySystem sys;
    auto book = std::make_shared<Book>("B3", "Test Book 2", "Author", 321);
    auto patron = std::make_shared<StudentPatron>("S3", "Student");
    sys.addItem(book);
    sys.addPatron(patron);
    sys.checkoutItem("B3", "S3");
    assert(book->isCheckedOut());
    sys.returnItem("B3", "S3");
    assert(!book->isCheckedOut());
}

int main() {
    testAddAndFindItem();
    testAddAndFindPatron();
    testCheckoutAndReturn();
    std::cout << "All tests passed!\n";
    return 0;
}
