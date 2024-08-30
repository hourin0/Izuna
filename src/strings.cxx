#include <izuna/enums.hpp>

#include <string>

namespace izuna {

static const char *DATA_TYPE_STR[] = {
    "None",
    "String",
    "Float",
    "Bool",
    "Integer"
};

std::string Type::ToString(uint8_t type) {
    return std::string(DATA_TYPE_STR[(int)type]);
}

uint8_t Type::FromString(const std::string &str) {
    for (uint8_t i=0; i<Type::Integer; i++)
        if (str.compare(DATA_TYPE_STR[i]))
            return i;

    return Type::None;
}

}

