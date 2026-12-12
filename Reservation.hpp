#ifndef RESERVATION_HPP
#define RESERVATION_HPP

#include <iostream>
#include <vector>
#include <string>
#include <limits>


class UI;
class Room;
class Guest;
class Reservation;
class Manager;
class CheckInManager;
class CheckOutManager;
class MakeReservation;
class CancelReservation;
class BookingValidator;
class RoomSearch;
class HousekeeperTracker;
class MenuManager;
class GuestHistory;
class RevenueReporter;
class SystemBackup;
class Reservation {
private:
    std::string reservationID;
    std::string guestName;
    int startDay;
    int endDay;
    Room* reservedRoom;

public:
    Reservation(std::string id = "", std::string name = "", int start = 0, int end = 0, Room* room = nullptr);

    void setReservationID(std::string id);
    void setDates(int start, int end);
    void setRoom(Room* room);

    std::string getReservationID() const;
    std::string getGuestName() const;
    int getStartDay() const;
    int getEndDay() const;
    Room* getReservedRoom() const;
    double calculateTotalAmount(int numberOfNights) const;
};

#endif // RESERVATION_HPP