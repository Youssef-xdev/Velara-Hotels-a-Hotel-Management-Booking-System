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

bool GuestHistory::checkPassword() {
    string input;
    cout << "Enter admin password: ";
    cin >> input;
    if (input == adminPassword) return true;
    cout << "Access denied.\n";
    return false;
}

int GuestHistory::findByIDAndName(int id, string name) {
    for (int i = 0; i < (int)guests.size(); i++)
        if (guests[i].guestID == id && guests[i].name == name) return i;
    return -1;
}

void GuestHistory::printGuest(GuestRecord& g) {
    cout << "\n===== Guest History =====\n";
    cout << "ID   : " << g.guestID << "\nName : " << g.name << "\nTotal Stays: " << g.stays.size() << "\n";
    for (int i = 0; i < (int)g.stays.size(); i++) {
        cout << "Stay " << i+1 << ":\n";
        cout << "  Room: " << g.stays[i].roomNumber << "\n";
        cout << "  Check-in: " << g.stays[i].checkIn << "\n";
        cout << "  Check-out: " << g.stays[i].checkOut << "\n";
        cout << "  Paid: $" << g.stays[i].amountPaid << "\n";
    }
    cout << "=========================\n";
}

GuestHistory::GuestHistory() {
    GuestRecord g1; g1.guestID = 101; g1.name = "Youssef";
    g1.stays.push_back({"2025-01-10","2026-01-15",101,500.0}); guests.push_back(g1);
    GuestRecord g2; g2.guestID = 102; g2.name = "Ahmed";
    g2.stays.push_back({"2025-02-20","2026-02-25",102,400.0}); guests.push_back(g2);
    GuestRecord g3; g3.guestID = 201; g3.name = "Sara";
    g3.stays.push_back({"2025-03-01","2026-03-05",201,700.0}); guests.push_back(g3);
}

void GuestHistory::searchGuest() {
    if (!checkPassword()) return;
    int id; string name;
    cout << "Enter guest ID: "; cin >> id;
    cin.ignore();
    cout << "Enter guest name: "; getline(cin, name);
    int index = findByIDAndName(id, name);
    if (index == -1) cout << "No guest found with ID: " << id << " and Name: " << name << "\n";
    else printGuest(guests[index]);
}
