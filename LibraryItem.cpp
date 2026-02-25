// LibraryItem.cpp
#include "LibraryItem.h"

LibraryItem::LibraryItem(const std::string& id, const std::string& title)
    : id(id), title(title), checkedOut(false) {}

std::string LibraryItem::getId() const { return id; }
std::string LibraryItem::getTitle() const { return title; }
bool LibraryItem::isCheckedOut() const { return checkedOut; }
void LibraryItem::setCheckedOut(bool status) { checkedOut = status; }

// Book.cpp
#include "Book.h"

Book::Book(const std::string& id, const std::string& title, const std::string& author, int pages)
    : LibraryItem(id, title), author(author), pages(pages) {}
std::string Book::getType() const { return "Book"; }
std::string Book::getAuthor() const { return author; }
int Book::getPages() const { return pages; }

// Magazine.cpp
#include "Magazine.h"

Magazine::Magazine(const std::string& id, const std::string& title, int issue)
    : LibraryItem(id, title), issue(issue) {}
std::string Magazine::getType() const { return "Magazine"; }
int Magazine::getIssue() const { return issue; }

// DVD.cpp
#include "DVD.h"

DVD::DVD(const std::string& id, const std::string& title, int duration)
    : LibraryItem(id, title), duration(duration) {}
std::string DVD::getType() const { return "DVD"; }
int DVD::getDuration() const { return duration; }
