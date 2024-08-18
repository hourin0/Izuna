#include <izuna/record.hpp>

#include <string>

namespace izuna {

std::string Record::Export(void) const {
    std::string desc{};

    desc += std::to_string(GetId());

    return desc;
}

int Record::Import(const std::string &str) {
    (void)str;
    return 0;
}

}

