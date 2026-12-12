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

Guest::Guest(string passportNumber, string fullName, string visaNumber, string idNum, string contactInfo) {
    this->passportNumber = passportNumber;
    this->fullName = fullName;
    this->visaNumber = visaNumber;
    this->idNum = idNum;
    this->contactInfo = contactInfo;
    this->assignedRoomNumber = 0;
    this->hasRoomKey = false;
}

void Guest::setPassportNumber(string p) { passportNumber = p; }
void Guest::setVisaNumber(string v) { visaNumber = v; }
void Guest::setIdNum(string id) { idNum = id; }
void Guest::updateContactInfo(string newContact) { contactInfo = newContact; }

void Guest::setRoomNumber(int r) { assignedRoomNumber = r; }
void Guest::assignKey(bool status) { hasRoomKey = status; }

string Guest::getPassportNumber() const { return passportNumber; }
string Guest::getVisaNumber() const { return visaNumber; }
string Guest::getIdNum() const { return idNum; }
string Guest::getContactInfo() const { return contactInfo; }
string Guest::getName() const { return fullName; }
int Guest::getAssignedRoomNumber() const { return assignedRoomNumber; }
bool Guest::checkKeyStatus() const { return hasRoomKey; }

void Guest::displayInfo() const {
    cout << "Passport Number: " << passportNumber << endl;
    cout << "Full Name: " << fullName << endl;
    cout << "Visa Number: " << visaNumber << endl;
    cout << "ID Number: " << idNum << endl;
    cout << "Contact Info: " << contactInfo << endl;
    if (assignedRoomNumber != 0) {
        cout << "Assigned Room: " << assignedRoomNumber << endl;
        cout << "Key Access: " << (hasRoomKey ? "Yes" : "No") << endl;
    }
}