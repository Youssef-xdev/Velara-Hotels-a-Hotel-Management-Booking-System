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

Manager::Manager() {
    password = "admin123";
    roomNumbers[0] = 101;
    roomNumbers[1] = 102;
    roomNumbers[2] = 201;
    rooms[0] = Room(roomNumbers[0], "Single", 50.0);
    rooms[1] = Room(roomNumbers[1], "Double", 80.0);
    rooms[2] = Room(roomNumbers[2], "Suite", 150.0);
    roomCount = 3;
}

bool Manager::login(string pwd) {
    return pwd == password;
}

void Manager::UpdateRoomPricing() {
    int num;
    cout << "Enter room number: ";
    cout.flush(); 
    cin >> num;
    
    for (int i = 0; i < roomCount; i++) {
        if (num == roomNumbers[i]) {
            double newPrice;
            cout << "Enter new price: ";
            cin >> newPrice;
            rooms[i].setRoomDetails(roomNumbers[i], rooms[i].getRoomType(), newPrice);
            cout << "Price updated successfully!\n";
            return;
        }
    }
    cout << "Room not found.\n";
}