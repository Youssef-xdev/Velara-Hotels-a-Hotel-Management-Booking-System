#ifndef MANAGER_HPP
#define MANAGER_HPP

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

#include "Room.hpp"

using namespace std;

class Manager {
private:
    string password;
    int roomNumbers[10];
    Room rooms[10];
    int roomCount;

public:
    Manager();
    bool login(string pwd);
    void UpdateRoomPricing();
};

#endif