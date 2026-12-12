#ifndef CHECKINMANAGER_HPP
#define CHECKINMANAGER_HPP

#include <string>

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

class CheckInManager {
public:
    // reservationId: the ID printed when the guest made their reservation
    // guest.getName() must match the name used at reservation time
    Reservation CheckIn(Guest& guest, Room& room, const std::string& reservationId);
};

#endif
