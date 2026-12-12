#ifndef GUEST_HISTORY_HPP
#define GUEST_HISTORY_HPP

#include <iostream>
#include <vector>
#include <string>

struct Stay {
    std::string checkIn;
    std::string checkOut;
    int roomNumber;
    double amountPaid;
};

struct GuestRecord {
    int guestID;
    std::string name;
    std::vector<Stay> stays;
};

class GuestHistory {
private:
    std::vector<GuestRecord> guests;
    std::string adminPassword = "admin123";

    bool checkPassword();
    int findByIDAndName(int id, std::string name);
    void printGuest(GuestRecord& g);

public:
    GuestHistory();
    void searchGuest();
};

#endif