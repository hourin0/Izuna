#ifndef IZUNA_DATA_HPP_
#define IZUNA_DATA_HPP_ 1

#include <string>
#include <variant>

#include <izuna/date.hpp>
#include <izuna/enums.hpp>

namespace izuna {

// Contains the data for Records.
class Data {
public:
    // TODO: should these throw anything, or should they
    // return a default value?
    operator int(void) const;
    operator float(void) const;
    operator double(void) const;
    operator bool(void) const;
    operator const Date&(void) const;
    operator const std::string&(void) const;
    operator const char*(void) const;

    bool operator <(const Data&) const;

    Data(int);
    Data(float);
    Data(double);
    Data(bool);
    Data(const Date&);
    Data(const std::string&);
    Data(const char*);

    Data(void) = default;

    Type GetType(void) const;

    std::string ToString(void) const;

    static Data Default(Type);

private:
    // TODO: is there a way to do this without using too much
    // STL and templates. They slow down the compiling process.
    typedef std::variant<
        int,
        double,
        bool,
        Date,
        std::string
    > Variant;

    Variant data;
    Type type;
};

}

#endif

