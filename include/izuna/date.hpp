#ifndef IZUNA_DATE_HPP_
#define IZUNA_DATE_HPP_ 1

#include <cstdint>

#include <string>

namespace izuna {

struct Date {
    // Izuna defaults to DD/MM/YYYY
    Date(uint8_t day, uint8_t month, uint64_t year);
    std::string ToString(void) const;

    bool IsLeapYear(void) const;
    bool IsValid(void) const;

    bool operator ==(const Date&) const;
    bool operator <(const Date&) const;
    bool operator >(const Date&) const;

    uint8_t day, month;
    uint64_t year;
};

}

#endif

