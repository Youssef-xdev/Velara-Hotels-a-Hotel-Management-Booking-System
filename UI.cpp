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

int UI::MainMenu() {
    int choice;
    cout << "\n===== HOTEL SYSTEM =====" << endl;
    cout << "1. View Room Details" << endl;
    cout << "2. Manager Login" << endl;
    cout << "3. Create Guest Reservation" << endl;
    cout << "0. Exit" << endl;
    cout << "Choice: ";
    cin >> choice;
    return choice;
}

void UI::LoginMenu(string &user, string &pass, string &type) {
    cout << "Username: "; cin >> user;
    cout << "Password: "; cin >> pass;
    cout << "Type (Manager/Receptionist): "; cin >> type;
}

void UI::Roomdetails(const Room& r) {
    r.DisplayRoomStatus();
}

void UI::PrintReceipt(double total) {
    cout << "--------------------------" << endl;
    cout << "Final Total: $" << total << endl;
    cout << "--------------------------" << endl;
}