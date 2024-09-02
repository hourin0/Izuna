#ifndef IZUNA_DATE_HPP_
#define IZUNA_DATE_HPP_ 1

#include <cstdint>

#include <string>

namespace izuna {

struct Date {
    // Izuna only supports converting date to string
    // with ISO8601 format.
    enum class Format {
        Abbreviated,    // Example: 2024/08/31
        Short,          // Example: 2024 Aug 31
        Full            // Example: 2024 August 31
    };

    // Izuna defaults to DD/MM/YYYY
    Date(uint8_t day, uint8_t month, uint64_t year);

    std::string ToString(
        Format = Format::Abbreviated,
        const std::string &delim = "/"
    ) const;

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

