#include <izuna/field.hpp>

#include <string>

#include <izuna/enums.hpp>
#include <izuna/izuna.hpp>

namespace izuna {

Field::Field(const std::string &name) {
    SetId(Hash(name));
}

Field::Field(const std::string &name, Type type) {
    SetId(Hash(name));
    SetType(type);
}

std::string Field::Export(void) const {
    std::string desc{};

    desc += ToString(GetType()) + "\x1F";
    desc += std::to_string(GetId());

    return desc;
}

int Field::Import(const std::string &str) {
    (void)str;
    return 0;
}

Type Field::GetType(void) const {
    return type;
}

void Field::SetType(Type type) {
    this->type = type;
}

}

