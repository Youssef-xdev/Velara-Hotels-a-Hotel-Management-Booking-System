#include <iostream>
#include <vector>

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

extern vector<Room> globalRoomsPool;

void RoomSearch::searchByType(string type) {
    cout << "\n[Search] Looking for room type: " << type << "\n";
    bool found = false;
    for (auto& room : globalRoomsPool) {
        if (room.getRoomType() == type) {
            cout << "- Room " << room.getRoomNumber() << " | $" << room.GetPricePerNight()
                 << "/night | " << (room.isAvailable() ? "Available" : "Occupied") << "\n";
            found = true;
        }
    }
    if (!found) cout << "No rooms found for type: " << type << "\n";
}

void RoomSearch::searchByPriceRange(double minPrice, double maxPrice) {
    cout << "\n[Search] Price range: $" << minPrice << " - $" << maxPrice << "\n";
    bool found = false;
    for (auto& room : globalRoomsPool) {
        if (room.GetPricePerNight() >= minPrice && room.GetPricePerNight() <= maxPrice) {
            cout << "- Room " << room.getRoomNumber() << " (" << room.getRoomType()
                 << ") $" << room.GetPricePerNight() << "/night\n";
            found = true;
        }
    }
    if (!found) cout << "No rooms found in that price range.\n";
}
