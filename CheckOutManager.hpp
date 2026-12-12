#ifndef CHECKOUTMANAGER_HPP
#define CHECKOUTMANAGER_HPP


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

class CheckOutManager {
public:
    double total(int nights, Room& r);
    void checkout(Guest& guest, Room& r, int nights, UI& ui);
};

#endif