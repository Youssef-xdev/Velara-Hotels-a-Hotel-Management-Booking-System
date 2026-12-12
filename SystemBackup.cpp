#include <iostream>
#include <fstream>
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

bool SystemBackup::checkPassword() {
    string input;
    cout << "Enter admin password: ";
    cin >> input;
    if (input == adminPassword) return true;
    cout << "Access denied.\n";
    return false;
}

SystemBackup::SystemBackup() {
    rooms.push_back({101, "Single", 50.0,  false});
    rooms.push_back({102, "Double", 80.0,  false});
    rooms.push_back({201, "Suite",  150.0, false});
    guests.push_back({101, "Youssef", 101, "2026-01-10", "2026-01-15"});
    guests.push_back({102, "Ahmed",   102, "2026-02-20", "2026-02-25"});
    guests.push_back({201, "Sara",    201, "2026-03-01", "2026-03-05"});
}

void SystemBackup::saveBackup() {
    if (!checkPassword()) return;
    ofstream file("backup.txt");
    if (!file.is_open()) { cout << "Error opening file!\n"; return; }
    file << "===== ROOMS =====\n";
    for (auto& r : rooms) {
        file << "Room: " << r.roomNumber << "\nType: " << r.roomType
             << "\nPrice: $" << r.price << "\nOccupied: " << (r.isOccupied ? "Yes":"No") << "\n---\n";
    }
    file << "\n===== GUESTS =====\n";
    for (auto& g : guests) {
        file << "ID: " << g.guestID << "\nName: " << g.name << "\nRoom: " << g.roomNumber
             << "\nCheck-in: " << g.checkIn << "\nCheck-out: " << g.checkOut << "\n---\n";
    }
    file.close();
    cout << "Backup saved to backup.txt\n";
}

void SystemBackup::loadBackup() {
    if (!checkPassword()) return;
    ifstream file("backup.txt");
    if (!file.is_open()) { cout << "No backup file found.\n"; return; }
    string line;
    cout << "\n===== Backup Contents =====\n";
    while (getline(file, line)) cout << line << "\n";
    file.close();
}
