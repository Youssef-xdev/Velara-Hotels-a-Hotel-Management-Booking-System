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

extern vector<Reservation> globalReservations;

void CancelReservation::cancelByReservationId(string resId) {
    for (size_t i = 0; i < globalReservations.size(); ++i) {
        if (globalReservations[i].getReservationID() == resId) {
            cout << "\n--- Cancellation ---\nReservation " << resId
                 << " for " << globalReservations[i].getGuestName() << " cancelled.\n";
            if (globalReservations[i].getReservedRoom() != nullptr) {
                globalReservations[i].getReservedRoom()->setAvailability(true);
                cout << "Room " << globalReservations[i].getReservedRoom()->getRoomNumber() << " is now Available.\n";
            }
            globalReservations.erase(globalReservations.begin() + i);
            return;
        }
    }
    cout << "Error: Reservation ID " << resId << " not found.\n";
}

void CancelReservation::cancelByRoomNumber(int roomNum) {
    for (size_t i = 0; i < globalReservations.size(); ++i) {
        if (globalReservations[i].getReservedRoom() != nullptr &&
            globalReservations[i].getReservedRoom()->getRoomNumber() == roomNum) {
            cout << "\n--- Cancellation ---\nRoom " << roomNum
                 << " reservation for " << globalReservations[i].getGuestName() << " cancelled.\n";
            globalReservations[i].getReservedRoom()->setAvailability(true);
            cout << "Room is now Available.\n";
            globalReservations.erase(globalReservations.begin() + i);
            return;
        }
    }
    cout << "Error: No active booking for Room " << roomNum << ".\n";
}
