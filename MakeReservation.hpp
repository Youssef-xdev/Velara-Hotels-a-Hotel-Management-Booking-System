#ifndef MAKERESERVATION_HPP
#define MAKERESERVATION_HPP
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
class MakeReservation {
public:
    void reserveRoom(std::string guestName, int roomNumber, int startDay, int endDay);
};

#endif // MAKERESERVATION_HPP