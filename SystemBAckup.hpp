#ifndef SYSTEM_BACKUP_HPP
#define SYSTEM_BACKUP_HPP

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

struct RoomBackup {
    int roomNumber;
    std::string roomType;
    double price;
    bool isOccupied;
};

struct GuestBackup {
    int guestID;
    std::string name;
    int roomNumber;
    std::string checkIn;
    std::string checkOut;
};

class SystemBackup {
private:
    std::string adminPassword = "admin123";
    bool checkPassword();

public:
    SystemBackup();
    std::vector<RoomBackup> rooms;
    std::vector<GuestBackup> guests;

    void saveBackup();
    void loadBackup();
};

#endif