#ifndef DATE_TIME_UTILITY_H
#define DATE_TIME_UTILITY_H

#include "Types.h"

#include <string>

class DateTimeUtility {
public:
    static bool validateDate(const Date& date);
    static bool validateDateTime(const DateTime& dateTime);

    static Date currentDate();
    static DateTime currentDateTime();

    static bool isFutureDateTime(const DateTime& dateTime);
    static int extractYear(const Date& date);

    static Duration calculateDurationSeconds(
        const DateTime& start,
        const DateTime& end
    );
};

#endif
