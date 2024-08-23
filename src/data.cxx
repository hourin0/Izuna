#include <izuna/data.hpp>

#include <string>

#include <izuna/enums.hpp>

namespace izuna {

Data::operator int(void) const {
    if (type == Type::Float)
        return (int)std::get<float>(data);

    return std::get<int>(data);
}

Data::operator float(void) const {
    if (type == Type::Integer)
        return (float)std::get<int>(data);

    return std::get<float>(data);
}

Data::operator const std::string&(void) const {
    return std::get<std::string>(data);
}

Data::Data(int arg) : data(arg), type(Type::Integer) { }

Data::Data(float arg) : data(arg), type(Type::Float) { }

Data::Data(const std::string &arg) : data(arg), type(Type::String) { }

Data::Data(double arg) : data((float)arg), type(Type::Float) { }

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

        default:
            break;
    }

    return str;
}

}

