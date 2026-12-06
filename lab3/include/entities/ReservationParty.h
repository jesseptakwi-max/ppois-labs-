#pragma once

#include <string>

class ReservationParty {
public:
    ReservationParty(
        const std::string& guestName,
        const std::string& contactPhone,
        int partySize,
        const std::string& specialRequests = ""
    );

    void updateGuestName(const std::string& guestName);
    void updateContactPhone(const std::string& contactPhone);
    void changePartySize(int partySize);
    void updateSpecialRequests(const std::string& requests);

    bool hasSpecialRequests() const;

    const std::string& getGuestName() const;
    const std::string& getContactPhone() const;
    int getPartySize() const;
    const std::string& getSpecialRequests() const;

private:
    std::string guestName;
    std::string contactPhone;
    int partySize;
    std::string specialRequests;
};
