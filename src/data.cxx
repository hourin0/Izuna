#include <izuna/data.hpp>

#include <string>

#include <izuna/enums.hpp>

namespace izuna {

Data::operator int(void) const {
    return std::get<int>(data);
}

Data::operator float(void) const {
    return std::get<float>(data);
}

Data::operator const std::string&(void) const {
    return std::get<std::string>(data);
}

Data::Data(int arg) {
    type = Type::Integer;
    data = Data::Variant(arg);
}

Data::Data(float arg) {
    type = Type::Float;
    data = Data::Variant(arg);
}

Data::Data(const std::string &arg) {
    type = Type::String;
    data = Data::Variant(arg);
}

Type Data::GetType(void) const {
    return type;
}

std::string Data::ToString(void) const {
    std::string str{};

    switch (type) {
        case Type::Integer:
            str = std::to_string((int)*this);
            break;

        case Type::Float:
            str = std::to_string((float)*this);
            break;

        case Type::String:
            str = (const std::string&)*this;
            break;
    }

    return str;
}

}

