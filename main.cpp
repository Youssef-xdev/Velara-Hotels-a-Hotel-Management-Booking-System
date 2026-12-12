#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <cctype>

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


vector<Room> globalRoomsPool = {
    Room(101, "Single",  99.99),
    Room(102, "Double", 149.99),
    Room(103, "Double", 149.99),
    Room(201, "Suite",  299.99),
    Room(202, "Suite",  299.99)
};


vector<Guest> activeGuests;


int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) return value;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number.\n";
    }
}


void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

Guest collectGuestCheckIn() {
    string name, contact, docChoice, docNum, visa = "";
    cout << "Full name:       "; getline(cin, name);
    cout << "Contact info:    "; getline(cin, contact);
    
    while (true) {
        cout << "Verification Document (Type 'ID' or 'Passport'): ";
        getline(cin, docChoice);
        
        for (auto &c : docChoice) c = tolower(c);

        if (docChoice == "id") {
            cout << "Enter ID number: "; getline(cin, docNum);
            
            return Guest("", name, "", docNum, contact); 
        } 
        else if (docChoice == "passport") {
            cout << "Enter Passport number: "; getline(cin, docNum);
            cout << "Enter Visa number (Optional, press Enter to skip): "; getline(cin, visa);
            
            return Guest(docNum, name, visa, "", contact);
        } 
        else {
            cout << "Invalid choice. Please explicitly type 'ID' or 'Passport'.\n";
        }
    }
}


Room* findRoom(int roomNumber) {
    for (auto& r : globalRoomsPool)
        if (r.getRoomNumber() == roomNumber)
            return &r;
    return nullptr;
}


void roomMenu(RoomSearch& rs, HousekeeperTracker& hk) {
    int choice;
    do {
        cout << "\n--- Room Management ---\n"
             << "1. Display all rooms\n"
             << "2. Search by type\n"
             << "3. Search by price range\n"
             << "4. Mark room as cleaned\n"
             << "0. Back\n";
        choice = readInt("Choice: ");

        if (choice == 1) {
            cout << "\n";
            for (auto& r : globalRoomsPool) r.DisplayRoomStatus();

        } else if (choice == 2) {
            string type;
            cout << "Enter type (Single / Double / Suite): ";
            cin >> type;
            rs.searchByType(type);

        } else if (choice == 3) {
            double mn = 0, mx = 0;
            cout << "Min price: $"; cin >> mn;
            cout << "Max price: $"; cin >> mx;
            rs.searchByPriceRange(mn, mx);

        } else if (choice == 4) {
            int rnum = readInt("Enter room number: ");
            Room* r = findRoom(rnum);
            if (r) hk.completeCleaning(*r);
            else   cout << "Room " << rnum << " not found.\n";

        } else if (choice != 0) {
            cout << "Invalid option.\n";
        }
    } while (choice != 0);
}


void reservationMenu(MakeReservation& mr, CancelReservation& cr, BookingValidator& bv) {
    int choice;
    do {
        cout << "\n--- Reservations ---\n"
             << "1. Make a reservation\n"
             << "2. Cancel by reservation ID\n"
             << "3. Cancel by room number\n"
             << "4. Check room availability\n"
             << "0. Back\n";
        choice = readInt("Choice: ");

        if (choice == 1) {
            string name;
            clearInput();
            cout << "Guest name:  "; getline(cin, name);
            int room  = readInt("Room number: ");
            int start = readInt("Start day:   ");
            int end   = readInt("End day:     ");
            mr.reserveRoom(name, room, start, end);

        } else if (choice == 2) {
            string id;
            cout << "Reservation ID: "; cin >> id;
            cr.cancelByReservationId(id);

        } else if (choice == 3) {
            int rnum = readInt("Room number: ");
            cr.cancelByRoomNumber(rnum);

        } else if (choice == 4) {
            int room  = readInt("Room number: ");
            int start = readInt("Start day:   ");
            int end   = readInt("End day:     ");
            cout << (bv.isRoomAvailable(room, start, end)
                     ? "Room is AVAILABLE.\n"
                     : "Room is NOT available.\n");

        } else if (choice != 0) {
            cout << "Invalid option.\n";
        }
    } while (choice != 0);
}

void checkInMenu(UI& ui, CheckInManager& ci) {
    cout << "\n--- Guest Check-In ---\n";
    clearInput();
    Guest g = collectGuestCheckIn();
    int rnum = readInt("Room number:    ");
    string resId;
    cout << "Reservation ID: "; cin >> resId;

    Room* r = findRoom(rnum);
    if (!r) {
        cout << "Room " << rnum << " not found.\n";
        return;
    }
    if (!r->isAvailable()) {
        cout << "Room " << rnum << " is not available (occupied or dirty).\n";
        return;
    }

    ui.Roomdetails(*r);
    
    Reservation res = ci.CheckIn(g, *r, resId);
    
    if (res.getReservedRoom() != nullptr) {
        activeGuests.push_back(g);
    }
}


void checkOutMenu(UI& ui, CheckOutManager& co, RevenueReporter& rr, int& bookingIdCounter) {
    cout << "\n--- Guest Check-Out ---\n";
    int rnum = readInt("Room number:   ");
    clearInput();

    Room* r = findRoom(rnum);
    if (!r) {
        cout << "Room " << rnum << " not found.\n";
        return;
    }

    // Find the guest currently occupying this room
    int guestIdx = -1;
    for (size_t i = 0; i < activeGuests.size(); ++i) {
        if (activeGuests[i].getAssignedRoomNumber() == rnum) {
            guestIdx = i;
            break;
        }
    }

    if (guestIdx == -1) {
        cout << "Error: No registered guest found in Room " << rnum << ".\n";
        return;
    }

    Guest& g = activeGuests[guestIdx];

    // Security Verification based on Check-In document
    string verifyInput;
    if (g.getIdNum() != "") {
        cout << "Verification Required: Guest registered with an ID.\n";
        cout << "Enter ID number for " << g.getName() << ": ";
        getline(cin, verifyInput);
        if (verifyInput != g.getIdNum()) {
            cout << "Check-Out Failed: Incorrect ID number.\n";
            return;
        }
    } else {
        cout << "Verification Required: Guest registered with a Passport.\n";
        cout << "Enter Passport number for " << g.getName() << ": ";
        getline(cin, verifyInput);
        if (verifyInput != g.getPassportNumber()) {
            cout << "Check-Out Failed: Incorrect Passport number.\n";
            return;
        }
    }

    cout << "\nVerification successful. Proceeding with check-out...\n";
    
    int nights = readInt("Nights stayed: ");
    double bill = co.total(nights, *r);
    co.checkout(g, *r, nights, ui);
    rr.addBooking(bookingIdCounter++, g.getName(), "check-in", "check-out", bill);

    // Remove from active hotel list
    activeGuests.erase(activeGuests.begin() + guestIdx);
}

void displayGuestInfo() {
    cout << "\n--- Display Active Guest Info ---\n";
    if (activeGuests.empty()) {
        cout << "No guests are currently checked in.\n";
        return;
    }
    
    int rnum = readInt("Enter room number to view guest: ");
    for (const auto& g : activeGuests) {
        if (g.getAssignedRoomNumber() == rnum) {
            cout << "\n";
            g.displayInfo();
            return;
        }
    }
    cout << "No active guest found in Room " << rnum << ".\n";
}


void roomServiceMenu(MenuManager& mm) {
    int choice;
    do {
        cout << "\n--- Room Service ---\n"
             << "1. View menu\n"
             << "2. Place order to room\n"
             << "0. Back\n";
        choice = readInt("Choice: ");

        if      (choice == 1) mm.displayMenu();
        else if (choice == 2) mm.orderToRoom();
        else if (choice != 0) cout << "Invalid option.\n";
    } while (choice != 0);
}


void managerMenu(Manager& mgr, RevenueReporter& rr, GuestHistory& gh,
                 SystemBackup& sb, MenuManager& mm) {
    string pwd;
    cout << "\nEnter manager password: ";
    cin >> pwd;
    if (!mgr.login(pwd)) {
        cout << "Wrong password. Access denied.\n";
        return;
    }
    cout << "Manager access granted.\n";

    int choice;
    do {
        cout << "\n--- Manager Panel ---\n"
             << "1. Update room pricing\n"
             << "2. Revenue report\n"
             << "3. Guest history search\n"
             << "4. Save system backup\n"
             << "5. Load system backup\n"
             << "6. Add menu item\n"
             << "7. Print room food bill\n"
             << "8. Clear room food orders\n"
             << "0. Back\n";
        choice = readInt("Choice: ");

        if      (choice == 1) { mgr.UpdateRoomPricing(); }
        else if (choice == 2) {
            string s, e;
            cout << "Start date (YYYY-MM-DD): "; cin >> s;
            cout << "End date   (YYYY-MM-DD): "; cin >> e;
            rr.generateReport(s, e);
        }
        else if (choice == 3) { gh.searchGuest(); }
        else if (choice == 4) { sb.saveBackup(); }
        else if (choice == 5) { sb.loadBackup(); }
        else if (choice == 6) { mm.addMenuItem(); }
        else if (choice == 7) { mm.printRoomBill(); }
        else if (choice == 8) { mm.clearRoomOrders(); }
        else if (choice != 0) { cout << "Invalid option.\n"; }
    } while (choice != 0);
}


int main() {
    UI                 ui;
    Manager            manager;
    CheckInManager     checkInMgr;
    CheckOutManager    checkOutMgr;
    MakeReservation    makeRes;
    CancelReservation  cancelRes;
    BookingValidator   bookingVal;
    RoomSearch         roomSearch;
    HousekeeperTracker housekeeper;
    MenuManager        menuMgr;
    GuestHistory       guestHistory;
    RevenueReporter    revenueReporter;
    SystemBackup       systemBackup;
    int                bookingIdCounter = 1;

    cout << "========================================\n";
    cout << "   Welcome to the Hotel Booking System  \n";
    cout << "========================================\n";

    bool running = true;
    while (running) {
        cout << "\n===== MAIN MENU =====\n"
             << "1. Room Management\n"
             << "2. Reservations\n"
             << "3. Check-In Guest\n"
             << "4. Check-Out Guest\n"
             << "5. Display Active Guest Info\n"
             << "6. Room Service\n"
             << "7. Manager Panel\n"
             << "0. Exit\n";
        int choice = readInt("Choice: ");

        switch (choice) {
            case 1: roomMenu(roomSearch, housekeeper);                                    break;
            case 2: reservationMenu(makeRes, cancelRes, bookingVal);                      break;
            case 3: checkInMenu(ui, checkInMgr);                                          break;
            case 4: checkOutMenu(ui, checkOutMgr, revenueReporter, bookingIdCounter);     break;
            case 5: displayGuestInfo();                                                    break;
            case 6: roomServiceMenu(menuMgr);                                             break;
            case 7: managerMenu(manager, revenueReporter, guestHistory, systemBackup, menuMgr); break;
            case 0:
                running = false;
                cout << "\nThank you for using the Hotel System. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice, please try again.\n";
                break;
        }
    }

    return 0;
}