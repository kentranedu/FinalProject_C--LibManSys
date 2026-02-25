/**
 * @file Reservation.h
 * @brief Reservation for a library item by a patron.
 */
#pragma once
#include <string>
#include <memory>
#include "LibraryItem.h"
#include "LibraryPatron.h"
#include <ctime>

/**
 * @brief Reservation for a library item by a patron.
 */
class Reservation final {
    std::string reservationId;
    std::unique_ptr<LibraryItem> item;
    std::unique_ptr<LibraryPatron> patron;
    std::time_t reservedAt;
    bool fulfilled;
public:
    /**
     * @brief Construct a new Reservation.
     */
    explicit Reservation(const std::string& reservationId, std::unique_ptr<LibraryItem> item, std::unique_ptr<LibraryPatron> patron);
    /** @brief Get the reservation ID. */
    const std::string& getReservationId() const;
    /** @brief Get the reserved item. */
    LibraryItem* getItem() const;
    /** @brief Get the patron who reserved. */
    LibraryPatron* getPatron() const;
    /** @brief Get the reservation time. */
    std::time_t getReservedAt() const;
    /** @brief Check if fulfilled. */
    bool isFulfilled() const;
    /** @brief Mark as fulfilled. */
    void fulfill();
};
