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

void HousekeeperTracker::completeCleaning(Room& room) {
    // Check if the room is unrentable (occupied or dirty)
    if (room.isAvailable() == false) {
        
        // Tracker sets room back to true (Clean & Ready for Check-in!)
        room.setAvailability(true);
        
        cout << "🧹 [Housekeeper Tracker]: Room " << room.getRoomNumber() 
             << " has been fully sanitized and reset to AVAILABLE!" << endl;
    } else {
        cout << "ℹ️ Room " << room.getRoomNumber() << " is already clean." << endl;
    }
}