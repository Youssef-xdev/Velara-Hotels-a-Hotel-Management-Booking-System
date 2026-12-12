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

extern vector<Room> globalRoomsPool;
extern vector<Reservation> globalReservations;
extern int nextReservationIdCounter;
extern Room* findRoomInPool(int roomNumber);

void MakeReservation::reserveRoom(string guestName, int roomNumber, int startDay, int endDay) {
    BookingValidator validator;
    Room* targetRoom = findRoomInPool(roomNumber);
    if (targetRoom == nullptr) {
        cout << "Error: Room " << roomNumber << " does not exist.\n";
        return;
    }
    if (validator.isRoomAvailable(roomNumber, startDay, endDay)) {
        string resIdStr = "RES" + to_string(nextReservationIdCounter++);
        Reservation newRes(resIdStr, guestName, startDay, endDay, targetRoom);
        globalReservations.push_back(newRes);
        // NOTE: Do NOT mark room as unavailable here.
        // The room stays available until the guest physically checks in.
        cout << "Success: Room " << roomNumber << " reserved for " << guestName
             << ". Reservation ID: " << resIdStr << "\n";
        cout << "Please use Check-In when the guest arrives to occupy the room.\n";
    } else {
        cout << "Error: Room " << roomNumber << " is already booked for those days.\n";
    }
}
