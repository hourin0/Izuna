#include <izuna/enums.hpp>

#include <stdexcept>
#include <string>

namespace izuna {

static const char *DATA_TYPE_STR[] = {
    "None",
    "String",
    "Float",
    "Bool",
    "Date",
    "Integer"
};

std::string Type::ToString(uint8_t type) {
    return std::string(DATA_TYPE_STR[(int)type]);
}

Type::Enum Type::FromString(const std::string &str) {
    for (uint8_t i=0; i<=Type::Integer; i++)
        if (str.compare(DATA_TYPE_STR[i]) == 0)
            return (Type::Enum)i;

    throw std::invalid_argument("Unknown type " + str);
}

}

