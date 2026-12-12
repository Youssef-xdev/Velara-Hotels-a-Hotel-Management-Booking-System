#ifndef REVENUE_REPORTER_HPP
#define REVENUE_REPORTER_HPP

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

struct Booking {
    int bookingID;
    std::string guestName;
    std::string checkIn;   
    std::string checkOut;  
    double amount;
};

class RevenueReporter {
private:
    std::vector<Booking> bookings;
    bool isInRange(std::string date, std::string start, std::string end);

public:
    void addBooking(int id, std::string guestName, std::string checkIn, std::string checkOut, double amount);
    void generateReport(std::string startDate, std::string endDate);
};

#endif