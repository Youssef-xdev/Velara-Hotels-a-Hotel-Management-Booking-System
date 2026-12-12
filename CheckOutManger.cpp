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

double CheckOutManager::total(int nights, Room& r) {
    double p = r.GetPricePerNight();
    return nights * p;
}

void CheckOutManager::checkout(Guest& guest, Room& r, int nights, UI& ui) {
   
    guest.setRoomNumber(0);
    guest.assignKey(false);
    
  
    r.setAvailability(false); 
    
    cout << "Check-out processing successful! Room " << r.getRoomNumber() << " is now vacant but needs cleaning." << endl;
    

    double finalBill = total(nights, r);
    ui.PrintReceipt(finalBill);
}