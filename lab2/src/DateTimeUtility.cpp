#include "DateTimeUtility.h"

#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace {
bool isDigits(const std::string& value, std::size_t start,
              std::size_t length) {
    for (std::size_t i = start; i < start + length; ++i) {
        if (value[i] < '0' || value[i] > '9') {
            return false;
        }
    }
    return true;
}

bool isLeapYear(int year) {
    return year % 400 == 0 ||
           (year % 4 == 0 && year % 100 != 0);
}

bool parseDateTime(const DateTime& value, int& year, int& month,
                   int& day, int& hour, int& minute, int& second) {
    if (!DateTimeUtility::validateDateTime(value)) {
        return false;
    }

    year = std::stoi(value.substr(0, 4));
    month = std::stoi(value.substr(5, 2));
    day = std::stoi(value.substr(8, 2));
    hour = std::stoi(value.substr(11, 2));
    minute = std::stoi(value.substr(14, 2));
    second = std::stoi(value.substr(17, 2));
    return true;
}

long long daysFromCivil(int year, unsigned month, unsigned day) {
    year -= month <= 2;
    const int era = (year >= 0 ? year : year - 399) / 400;
    const unsigned yearOfEra =
        static_cast<unsigned>(year - era * 400);
    const unsigned dayOfYear =
        (153 * (month + (month > 2 ? -3 : 9)) + 2) / 5 + day - 1;
    const unsigned dayOfEra =
        yearOfEra * 365 + yearOfEra / 4 - yearOfEra / 100 + dayOfYear;

    return static_cast<long long>(era) * 146097 + dayOfEra;
}

long long toSeconds(int year, int month, int day,
                    int hour, int minute, int second) {
    const long long days = daysFromCivil(
        year, static_cast<unsigned>(month), static_cast<unsigned>(day)
    );

    return days * 86400
        + static_cast<long long>(hour) * 3600
        + static_cast<long long>(minute) * 60
        + second;
}
}

bool DateTimeUtility::validateDate(const Date& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }

    if (!isDigits(date, 0, 4) || !isDigits(date, 5, 2) ||
        !isDigits(date, 8, 2)) {
        return false;
    }

    const int year = std::stoi(date.substr(0, 4));
    const int month = std::stoi(date.substr(5, 2));
    const int day = std::stoi(date.substr(8, 2));

    if (year < 1 || month < 1 || month > 12 || day < 1) {
        return false;
    }

    const int monthLengths[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    int maximumDay = monthLengths[month - 1];

    if (month == 2 && isLeapYear(year)) {
        maximumDay = 29;
    }

    return day <= maximumDay;
}

bool DateTimeUtility::validateDateTime(const DateTime& dateTime) {
    if (dateTime.size() != 19 || dateTime[10] != 'T' ||
        dateTime[13] != ':' || dateTime[16] != ':') {
        return false;
    }

    const Date date = dateTime.substr(0, 10);

    if (!validateDate(date) ||
        !isDigits(dateTime, 11, 2) ||
        !isDigits(dateTime, 14, 2) ||
        !isDigits(dateTime, 17, 2)) {
        return false;
    }

    const int hour = std::stoi(dateTime.substr(11, 2));
    const int minute = std::stoi(dateTime.substr(14, 2));
    const int second = std::stoi(dateTime.substr(17, 2));

    return hour <= 23 && minute <= 59 && second <= 59;
}

Date DateTimeUtility::currentDate() {
    const std::time_t now = std::time(nullptr);
    const std::tm* local = std::localtime(&now);

    if (local == nullptr) {
        throw std::runtime_error("Unable to obtain current date.");
    }

    std::ostringstream result;
    result << std::put_time(local, "%Y-%m-%d");
    return result.str();
}

DateTime DateTimeUtility::currentDateTime() {
    const std::time_t now = std::time(nullptr);
    const std::tm* local = std::localtime(&now);

    if (local == nullptr) {
        throw std::runtime_error("Unable to obtain current date and time.");
    }

    std::ostringstream result;
    result << std::put_time(local, "%Y-%m-%dT%H:%M:%S");
    return result.str();
}

bool DateTimeUtility::isFutureDateTime(const DateTime& dateTime) {
    if (!validateDateTime(dateTime)) {
        return false;
    }

    return dateTime > currentDateTime();
}

int DateTimeUtility::extractYear(const Date& date) {
    if (!validateDate(date)) {
        throw std::invalid_argument("Cannot extract year from invalid date.");
    }

    return std::stoi(date.substr(0, 4));
}

Duration DateTimeUtility::calculateDurationSeconds(
    const DateTime& start, const DateTime& end) {
    int startYear, startMonth, startDay, startHour, startMinute, startSecond;
    int endYear, endMonth, endDay, endHour, endMinute, endSecond;

    if (!parseDateTime(start, startYear, startMonth, startDay,
                       startHour, startMinute, startSecond) ||
        !parseDateTime(end, endYear, endMonth, endDay,
                       endHour, endMinute, endSecond)) {
        throw std::invalid_argument("Invalid date/time supplied.");
    }

    const long long startValue = toSeconds(
        startYear, startMonth, startDay,
        startHour, startMinute, startSecond
    );

    const long long endValue = toSeconds(
        endYear, endMonth, endDay,
        endHour, endMinute, endSecond
    );

    if (endValue < startValue) {
        throw std::invalid_argument("End date/time precedes start date/time.");
    }

    return static_cast<Duration>(endValue - startValue);
}
