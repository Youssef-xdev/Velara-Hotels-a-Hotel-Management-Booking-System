#include <vector>
#include <iostream>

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

// Global pools shared across the system
vector<Reservation> globalReservations;
int nextReservationIdCounter = 1;
extern vector<Room> globalRoomsPool;

Room* findRoomInPool(int roomNumber) {
    for (auto& r : globalRoomsPool)
        if (r.getRoomNumber() == roomNumber)
            return &r;
    return nullptr;
}

bool BookingValidator::isRoomAvailable(int roomNumber, int startDay, int endDay) {
    for (auto& res : globalReservations) {
        if (res.getReservedRoom() != nullptr &&
            res.getReservedRoom()->getRoomNumber() == roomNumber) {
            int resStart = res.getStartDay();
            int resEnd   = res.getEndDay();
            if (!(endDay < resStart || startDay > resEnd))
                return false;
        }
    }
    return true;
}
