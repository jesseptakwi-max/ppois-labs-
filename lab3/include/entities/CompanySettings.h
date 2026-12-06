#pragma once

#include <string>

class CompanySettings {
public:
    CompanySettings();

    void setCurrency(const std::string& currency);
    void setTimeZone(const std::string& timeZone);
    void setDefaultReservationMinutes(int minutes);
    void setMaximumPartySize(int size);
    void setCancellationNoticeHours(int hours);

    bool allowsPartySize(int size) const;
    bool requiresCancellationNotice(int hoursBefore) const;

    const std::string& getCurrency() const;
    const std::string& getTimeZone() const;
    int getDefaultReservationMinutes() const;
    int getMaximumPartySize() const;
    int getCancellationNoticeHours() const;

private:
    std::string currency;
    std::string timeZone;
    int defaultReservationMinutes;
    int maximumPartySize;
    int cancellationNoticeHours;
};
