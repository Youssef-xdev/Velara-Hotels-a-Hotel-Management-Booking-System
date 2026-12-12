#include "Guest.hpp"
#include "Room.hpp"
#include "Reservation.hpp"
#include <iostream>
#include <string>
#include <vector>

#include "UI.hpp"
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

extern vector<Reservation> globalReservations;

Reservation CheckInManager::CheckIn(Guest& guest, Room& room, const string& reservationId) {
    for (auto& res : globalReservations) {
        if (res.getReservationID() == reservationId &&
            res.getGuestName()     == guest.getName() &&
            res.getReservedRoom()  != nullptr &&
            res.getReservedRoom()->getRoomNumber() == room.getRoomNumber())
        {
            // Valid reservation found — occupy the room
            room.setAvailability(false);
            guest.setRoomNumber(room.getRoomNumber());
            guest.assignKey(true);

            cout << "Check-in successful!\n";
            cout << "  Guest          : " << guest.getName()           << "\n";
            cout << "  Room           : " << room.getRoomNumber()       << "\n";
            cout << "  Reservation ID : " << res.getReservationID()    << "\n";
            cout << "  Key issued     : Yes\n";

            return res;   
        }
    }


    cout << "Check-in failed: No reservation found for guest \""
         << guest.getName() << "\" with ID \"" << reservationId
         << "\" in room " << room.getRoomNumber() << ".\n";
    cout << "Please make a reservation first, or verify the name and ID.\n";

    return Reservation("", "", 0, 0, nullptr);
}
