#ifndef UI_HPP
#define UI_HPP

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
class UI {
public:
    int MainMenu();
    void LoginMenu(std::string &user, std::string &pass, std::string &type);
    void Roomdetails(const Room& r);
    void PrintReceipt(double total);
};

#endif