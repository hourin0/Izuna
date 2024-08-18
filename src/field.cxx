#include <izuna/field.hpp>

#include <string>

namespace izuna {

std::string Field::Export(void) const {
    std::string desc{};

    desc += std::to_string(GetId());

    return desc;
}

int Field::Import(const std::string &str) {
    (void)str;
    return 0;
}

}

