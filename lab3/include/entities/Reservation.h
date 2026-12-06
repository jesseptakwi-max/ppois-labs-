#pragma once

#include "entities/ReservationParty.h"

#include <string>

enum class ReservationStatus {
    Pending,
    Confirmed,
    Seated,
    Completed,
    Cancelled,
    NoShow
};

class Reservation {
public:
    Reservation(
        const ReservationParty& party,
        const std::string& date,
        const std::string& time,
        int durationMinutes,
        const std::string& notes = ""
    );
    Reservation(
        const std::string& id,
        const ReservationParty& party,
        const std::string& date,
        const std::string& time,
        int durationMinutes,
        ReservationStatus status,
        const std::string& notes
    );

    void confirm();
    void cancel();
    void markSeated();
    void complete();
    void markNoShow();
    void reschedule(const std::string& date, const std::string& time);
    void updateParty(const ReservationParty& party);
    void updateNotes(const std::string& notes);

    bool isActive() const;
    bool isForDate(const std::string& date) const;

    const std::string& getId() const;
    const ReservationParty& getParty() const;
    const std::string& getDate() const;
    const std::string& getTime() const;
    int getDurationMinutes() const;
    ReservationStatus getStatus() const;
    const std::string& getNotes() const;

private:
    void requireStatus(ReservationStatus expected, const std::string& action) const;

    std::string id;
    ReservationParty party;
    std::string date;
    std::string time;
    int durationMinutes;
    ReservationStatus status;
    std::string notes;
};
