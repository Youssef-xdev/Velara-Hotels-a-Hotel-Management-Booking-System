#ifndef ROOMSEARCH_HPP
#define ROOMSEARCH_HPP
#include <iostream>
#include <vector>
#include <string>
#include <limits>


class UI;
class Room;
class Guest;
class Reservation;
class Manager;
class CheckInManager;
class CheckOutManager;
class MakeReservation;
class CancelReservation;
class BookingValidator;
class RoomSearch;
class HousekeeperTracker;
class MenuManager;
class GuestHistory;
class RevenueReporter;
class SystemBackup;
class RoomSearch {
public:
    void searchByType(std::string type);
    void searchByPriceRange(double minPrice, double maxPrice);
};

#endif // ROOMSEARCH_HPP