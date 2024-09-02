#include <izuna/date.hpp>

#include <cstdint>

#include <string>

namespace izuna {

Date::Date(uint8_t day, uint8_t month, uint64_t year) :
    day(day),
    month(month),
    year(year) { }

std::string Date::ToString(void) const {
    std::string str;
    str += std::to_string(day) + "/";
    str += std::to_string(month) + "/";
    str += std::to_string(year);
    return str;
}

bool Date::operator =(const Date &date) const {
    return (day == date.day) &&
           (month == date.month) &&
           (year == date.year);
}

bool Date::operator <(const Date &date) const {
    return (day < date.day) &&
           (month < date.month) &&
           (year < date.year);
}

bool Date::operator >(const Date &date) const {
    return !(*this < date);
}

}

