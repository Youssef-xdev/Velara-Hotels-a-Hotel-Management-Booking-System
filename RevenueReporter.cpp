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

bool RevenueReporter::isInRange(string date, string start, string end) {
    return date >= start && date <= end;
}

void RevenueReporter::addBooking(int id, string guestName, string checkIn, string checkOut, double amount) {
    Booking b;
    b.bookingID = id; b.guestName = guestName;
    b.checkIn = checkIn; b.checkOut = checkOut; b.amount = amount;
    bookings.push_back(b);
}

void RevenueReporter::generateReport(string startDate, string endDate) {
    double total = 0; int count = 0;
    cout << "\n===== Revenue Report =====\n";
    cout << "Period: " << startDate << " to " << endDate << "\n--------------------------\n";
    for (auto& b : bookings) {
        if (isInRange(b.checkIn, startDate, endDate)) {
            cout << "Booking #" << b.bookingID << " | " << b.guestName << " | $" << b.amount << "\n";
            total += b.amount; count++;
        }
    }
    cout << "--------------------------\nTotal Bookings: " << count << "\nTotal Revenue: $" << total << "\n==========================\n";
}
