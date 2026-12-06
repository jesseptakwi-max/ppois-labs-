#pragma once

#include <string>

class DateTimeUtility {
public:
    static bool isValidDate(const std::string& date);
    static bool isValidTime(const std::string& time);
    static std::string currentDate();
};
