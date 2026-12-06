#include "utilities/DateTimeUtility.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

bool DateTimeUtility::isValidDate(const std::string& date) {
    if (date.size() != 10 || date[4] != '-' || date[7] != '-') {
        return false;
    }

    int year = 0;
    int month = 0;
    int day = 0;

    try {
        year = std::stoi(date.substr(0, 4));
        month = std::stoi(date.substr(5, 2));
        day = std::stoi(date.substr(8, 2));
    } catch (const std::exception&) {
        return false;
    }

    if (year < 1 || month < 1 || month > 12 || day < 1) {
        return false;
    }

    const bool leapYear =
        year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);

    const int daysInMonth[] = {
        31, leapYear ? 29 : 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    return day <= daysInMonth[month - 1];
}

bool DateTimeUtility::isValidTime(const std::string& time) {
    if (time.size() != 5 || time[2] != ':') {
        return false;
    }

    try {
        const int hours = std::stoi(time.substr(0, 2));
        const int minutes = std::stoi(time.substr(3, 2));
        return hours >= 0 && hours <= 23 &&
               minutes >= 0 && minutes <= 59;
    } catch (const std::exception&) {
        return false;
    }
}

std::string DateTimeUtility::currentDate() {
    const auto now = std::chrono::system_clock::now();
    const std::time_t current = std::chrono::system_clock::to_time_t(now);

    std::tm localTime{};

#ifdef _WIN32
    localtime_s(&localTime, &current);
#else
    localtime_r(&current, &localTime);
#endif

    std::ostringstream result;
    result << std::put_time(&localTime, "%Y-%m-%d");
    return result.str();
}
