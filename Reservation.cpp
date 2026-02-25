// Reservation.cpp
#include "Reservation.h"
#include <ctime>

Reservation::Reservation(const std::string& reservationId, std::unique_ptr<LibraryItem> item, std::unique_ptr<LibraryPatron> patron)
    : reservationId(reservationId), item(std::move(item)), patron(std::move(patron)), reservedAt(std::time(nullptr)), fulfilled(false) {}

const std::string& Reservation::getReservationId() const { return reservationId; }
LibraryItem* Reservation::getItem() const { return item.get(); }
LibraryPatron* Reservation::getPatron() const { return patron.get(); }
std::time_t Reservation::getReservedAt() const { return reservedAt; }
bool Reservation::isFulfilled() const { return fulfilled; }
void Reservation::fulfill() { fulfilled = true; }
