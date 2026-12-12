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

Reservation::Reservation(string id, string name, int start, int end, Room* room)
    : reservationID(id), guestName(name), startDay(start), endDay(end), reservedRoom(room) {}

void Reservation::setReservationID(string id) {
    reservationID = id;
}

void Reservation::setDates(int start, int end) {
    startDay = start;
    endDay = end;
}

void Reservation::setRoom(Room* room) {
    reservedRoom = room;
}

string Reservation::getReservationID() const {
    return reservationID;
}

string Reservation::getGuestName() const {
    return guestName;
}

int Reservation::getStartDay() const {
    return startDay;
}

int Reservation::getEndDay() const {
    return endDay;
}

Room* Reservation::getReservedRoom() const {
    return reservedRoom;
}

double Reservation::calculateTotalAmount(int numberOfNights) const {
    if (reservedRoom != nullptr) {
        return reservedRoom->GetPricePerNight() * numberOfNights;
    }
    cout << "Error: No room assigned to this reservation.\n";
    return 0;
}