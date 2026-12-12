#ifndef GUEST_HPP
#define GUEST_HPP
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

class Guest {
private:
    std::string passportNumber;
    std::string fullName;
    std::string visaNumber;
    std::string idNum;
    std::string contactInfo;
    int assignedRoomNumber; // Added for room linking
    bool hasRoomKey;        // Added for key tracking

public:
    Guest(std::string passportNumber, std::string fullName, std::string visaNumber, std::string idNum, std::string contactInfo);

    void setPassportNumber(std::string p);
    void setVisaNumber(std::string v);
    void setIdNum(std::string id);
    void updateContactInfo(std::string newContact);
    
    // Setters & Getters for tracking
    void setRoomNumber(int r);
    void assignKey(bool status);

    std::string getPassportNumber() const;
    std::string getVisaNumber() const;
    std::string getIdNum() const;
    std::string getContactInfo() const;
    std::string getName() const;
    int getAssignedRoomNumber() const;
    bool checkKeyStatus() const;

    void displayInfo() const;
};

#endif