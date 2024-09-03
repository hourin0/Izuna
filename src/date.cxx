#include <izuna/date.hpp>

#include <cstdint>

#include <string>

namespace izuna {

Date::Date(uint64_t year, uint8_t month, uint8_t day) :
    day(day),
    month(month),
    year(year) { }

static constexpr const char *MONTH_SHORT[12] = {
    "Jan",
    "Feb",
    "Mar",
    "Apr",
    "May",
    "Jun",
    "Jul",
    "Aug",
    "Sep",
    "Oct",
    "Nov",
    "Dec"
};

static constexpr const char *MONTH_FULL[12] = {
    "January",
    "February",
    "March",
    "April",
    "May",
    "June",
    "July",
    "August",
    "September",
    "October",
    "November",
    "December"
};

std::string Date::ToString(
    Format f,
    const std::string &delim
) const {

    std::string str;

    // Uses abbreviated format if date isn't valid so the program doesn't
    // segfault trying to print the 15th month in the year.
    if (IsValid())
        f = Format::Abbreviated;

    str += std::to_string(year) + delim;

    switch (f) {
        case Format::Abbreviated:
            str += std::to_string(month) + delim;
            break;

        case Format::Short:
            str += std::string(MONTH_SHORT[month - 1]) + delim;
            break;

        case Format::Full:
            str += std::string(MONTH_FULL[month - 1]) + delim;
            break;
    }

    str += std::to_string(day);

    return str;
}

bool Date::IsLeapYear(void) const {
    if (year % 400 == 0)
        return true;
    return (year % 4 == 0) && !(year % 100 == 0);
}

bool Date::IsValid(void) const {
    if (month > 12 || month == 0)
        return false;

    if (day == 0)
        return false;

    uint8_t maxDay = 30;

    if (month == 2) {
        if (IsLeapYear())
            maxDay = 29;
        else
            maxDay = 28;
    }

    else if (month < 8)
        maxDay += 1 * (month % 2);

    else if (month >= 8)
        maxDay += 1 * !(month % 2);

    return day <= maxDay;
}

bool Date::operator ==(const Date &date) const {
    return (day == date.day) &&
           (month == date.month) &&
           (year == date.year);
}

bool Date::operator <(const Date &date) const {
    if (year < date.year)
        return true;

    if (month < date.month)
        return true;

    if (day < date.day)
        return true;

    return false;
}

bool Date::operator >(const Date &date) const {
    return !(*this < date);
}

}

