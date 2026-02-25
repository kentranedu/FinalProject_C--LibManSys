// LibraryException.h
#pragma once
#include <stdexcept>
#include <string>

class LibraryException : public std::runtime_error {
public:
    explicit LibraryException(const std::string& message) : std::runtime_error(message) {}
};

class ItemNotFoundException : public LibraryException {
public:
    explicit ItemNotFoundException(const std::string& message) : LibraryException(message) {}
};

class PatronNotFoundException : public LibraryException {
public:
    explicit PatronNotFoundException(const std::string& message) : LibraryException(message) {}
};

class TransactionException : public LibraryException {
public:
    explicit TransactionException(const std::string& message) : LibraryException(message) {}
};
