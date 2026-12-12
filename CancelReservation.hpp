#ifndef CANCELRESERVATION_HPP
#define CANCELRESERVATION_HPP

#include <string>

class CancelReservation {
public:
    void cancelByReservationId(std::string resId);
    void cancelByRoomNumber(int roomNum);
};

#endif // CANCELRESERVATION_HPP