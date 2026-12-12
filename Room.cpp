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

Room::Room(int number, string type, double price)
    : roomNumber(number), roomType(type), pricePerNight(price), available(true) {}

void Room::setRoomDetails(int number, string type, double price) {
    roomNumber = number;
    roomType = type;
    pricePerNight = price;
}

void Room::setAvailability(bool status) {
    available = status;
}

bool Room::isAvailable() const {
    return available;
}

int Room::getRoomNumber() const {
    return roomNumber;
}

double Room::GetPricePerNight() const {
    return pricePerNight;
}

string Room::getRoomType() const {
    return roomType;
}

void Room::DisplayRoomStatus() const {
    cout << "--- Room Details ---\n";
    cout << "Room Number: " << roomNumber << "\n";
    cout << "Type: " << roomType << "\n";
    cout << "Price per Night: $" << pricePerNight << "\n";
    cout << "Status: " << (available ? "Available" : "Occupied") << "\n";
    cout << "--------------------\n";
}