#ifndef MENU_MANAGE_HPP
#define MENU_MANAGE_HPP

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
struct MenuItem {
    int itemID;
    std::string name;
    double price;
};

struct OrderItem {
    MenuItem item;
    int quantity;
};

struct RoomOrder {
    int roomNumber;
    std::vector<OrderItem> orders;
};

class MenuManager {
private:
    std::vector<MenuItem> menu;
    std::vector<RoomOrder> roomOrders;
    std::string adminPassword = "admin123";

    bool checkPassword();
    int findMenuItem(int itemID);
    int findRoomOrder(int roomNumber);
    void printGuest(RoomOrder& ro);

public:
    MenuManager();
    void addMenuItem();
    void displayMenu();
    void orderToRoom();
    void printRoomBill();
    void clearRoomOrders();
};

#endif