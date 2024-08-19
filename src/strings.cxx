#include <izuna/enums.hpp>

#include <string>

namespace izuna {

static const char *DATA_TYPE_STR[] = {
    "String",
    "Float",
    "Integer"
};
std::string ToString(Type type) {
    return std::string(DATA_TYPE_STR[(int)type]);
}

}

