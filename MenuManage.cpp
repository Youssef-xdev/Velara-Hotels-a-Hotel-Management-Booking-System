#include <iostream>
#include <vector>
#include <string>
#include <limits>

#include "UI.hpp"
#include "Room.hpp"
#include "Guest.hpp"
#include "Reservation.hpp"
#include "Manager.hpp"
#include "CheckInManager.hpp"
#include "CheckOutManager.hpp"
#include "MakeReservation.hpp"
#include "CancelReservation.hpp"
#include "BookingSystem.hpp"
#include "RoomSearch.hpp"
#include "HousekeeperTracker.hpp"
#include "MenuManage.hpp"
#include "GuestHistory.hpp"
#include "RevenueReporter.hpp"
#include "SystemBAckup.hpp"

using namespace std;

bool MenuManager::checkPassword() {
    string input;
    cout << "Enter admin password: ";
    cin >> input;
    if (input == adminPassword) return true;
    cout << "Access denied.\n";
    return false;
}

int MenuManager::findMenuItem(int itemID) {
    for (int i = 0; i < (int)menu.size(); i++)
        if (menu[i].itemID == itemID) return i;
    return -1;
}

int MenuManager::findRoomOrder(int roomNumber) {
    for (int i = 0; i < (int)roomOrders.size(); i++)
        if (roomOrders[i].roomNumber == roomNumber) return i;
    return -1;
}

void MenuManager::printGuest(RoomOrder& ro) {
    double total = 0;
    cout << "\n====== Room " << ro.roomNumber << " Food Bill ======\n";
    for (auto& o : ro.orders) {
        double sub = o.item.price * o.quantity;
        cout << o.item.name << " x" << o.quantity << " = $" << sub << "\n";
        total += sub;
    }
    cout << "Total: $" << total << "\n================================\n";
}

MenuManager::MenuManager() {
    RoomOrder r1; r1.roomNumber = 101; roomOrders.push_back(r1);
    RoomOrder r2; r2.roomNumber = 102; roomOrders.push_back(r2);
    RoomOrder r3; r3.roomNumber = 201; roomOrders.push_back(r3);
    menu.push_back({1, "Burger",       12.99});
    menu.push_back({2, "Pizza",        15.99});
    menu.push_back({3, "Caesar Salad", 8.99});
    menu.push_back({4, "Orange Juice", 4.99});
}

void MenuManager::addMenuItem() {
    if (!checkPassword()) return;
    MenuItem m;
    cout << "Enter item ID: "; cin >> m.itemID;
    cin.ignore();
    cout << "Enter item name: "; getline(cin, m.name);
    cout << "Enter item price: $"; cin >> m.price;
    menu.push_back(m);
    cout << "Item \"" << m.name << "\" added.\n";
}

void MenuManager::displayMenu() {
    if (menu.empty()) { cout << "Menu is empty!\n"; return; }
    cout << "\n========= Restaurant Menu =========\n";
    for (auto& m : menu)
        cout << "[" << m.itemID << "] " << m.name << " - $" << m.price << "\n";
    cout << "===================================\n";
}

void MenuManager::orderToRoom() {
    int roomNumber, itemID, quantity;
    displayMenu();
    cout << "Enter room number: "; cin >> roomNumber;
    int roomIndex = findRoomOrder(roomNumber);
    if (roomIndex == -1) { cout << "Room not found!\n"; return; }
    cout << "Enter item ID: "; cin >> itemID;
    cout << "Enter quantity: "; cin >> quantity;
    int menuIndex = findMenuItem(itemID);
    if (menuIndex == -1) { cout << "Item not found!\n"; return; }
    OrderItem oi; oi.item = menu[menuIndex]; oi.quantity = quantity;
    roomOrders[roomIndex].orders.push_back(oi);
    cout << "Order placed: " << quantity << "x " << menu[menuIndex].name << " -> Room " << roomNumber << "\n";
}

void MenuManager::printRoomBill() {
    if (!checkPassword()) return;
    int roomNumber;
    cout << "Enter room number: "; cin >> roomNumber;
    int roomIndex = findRoomOrder(roomNumber);
    if (roomIndex == -1) { cout << "No orders for Room " << roomNumber << "\n"; return; }
    printGuest(roomOrders[roomIndex]);
}

void MenuManager::clearRoomOrders() {
    if (!checkPassword()) return;
    int roomNumber;
    cout << "Enter room number to clear: "; cin >> roomNumber;
    int roomIndex = findRoomOrder(roomNumber);
    if (roomIndex == -1) { cout << "No orders for Room " << roomNumber << "\n"; return; }
    roomOrders.erase(roomOrders.begin() + roomIndex);
    cout << "Orders cleared for Room " << roomNumber << "\n";
}
