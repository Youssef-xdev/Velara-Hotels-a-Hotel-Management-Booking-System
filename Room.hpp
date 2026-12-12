#ifndef ROOM_HPP
#define ROOM_HPP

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

class Room {
private:
    int roomNumber;
    std::string roomType;
    double pricePerNight;
    bool available;

public:
    // This is the declaration that maps to your snippet
    Room() = default;
    Room(int number, std::string type, double price);

    int getRoomNumber() const;
    std::string getRoomType() const;
    double GetPricePerNight() const;
    bool isAvailable() const;
    void setAvailability(bool status);
    void setRoomDetails(int number, std::string type, double price);
    void DisplayRoomStatus() const;
};

#endif