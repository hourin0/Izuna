#include <izuna/data.hpp>

#include <stdexcept>
#include <string>

#include <izuna/date.hpp>
#include <izuna/enums.hpp>

namespace izuna {

Data::operator int(void) const {
    if (type == Type::Float)
        return (int)std::get<double>(data);

    return std::get<int>(data);
}

Data::operator float(void) const {
    if (type == Type::Integer)
        return (float)std::get<int>(data);

    return std::get<double>(data);
}

Data::operator double(void) const {
    if (type == Type::Integer)
        return (double)std::get<int>(data);

    return std::get<double>(data);
}

Data::operator bool(void) const {
    return std::get<bool>(data);
}

Data::operator const Date&(void) const {
    return std::get<Date>(data);
}

Data::operator const std::string&(void) const {
    return std::get<std::string>(data);
}

Data::operator const char *(void) const {
    return std::get<std::string>(data).c_str();
}

bool Data::operator <(const Data &that) const {
    if (this->GetType() != that.GetType())
        throw std::invalid_argument(
            "Cannot compare Data of different types."
        );

    if (this->GetType() == Type::None ||
        that.GetType() == Type::None)
        throw std::invalid_argument(
            "Cannot compare izuna::None data type."
        );

    switch (this->type) {
        case Type::Integer:
            return (int)*this < (int)that;
            break;

        // Also Type::Float and Type::Double.
        case Type::Real:
            return (double)*this < (double)that;
            break;

        case Type::String:
            return (const std::string&)*this < (const std::string&)that;
            break;

        case Type::Date:
            return (Date)*this < (Date)that;
            break;

        case Type::Bool:
            if ((bool)*this && !(bool)that)
                return true;
            else
                return false;

        default:
            return false;
            break;
    }
}

Data::Data(int arg) : data(arg), type(Type::Integer) { }

Data::Data(float arg) : data(arg), type(Type::Real) { }

Data::Data(double arg) : data(arg), type(Type::Real) { }

Data::Data(bool arg) : data(arg), type(Type::Bool) { }

Data::Data(const std::string &arg) : data(arg), type(Type::String) { }

Data::Data(const char *arg) : data(arg), type(Type::String) { }

Data::Data(const Date &arg) : data(arg), type(Type::Date) { }

Type Data::GetType(void) const {
    return type;
}

std::string Data::ToString(void) const {
    std::string str{};

    switch (type.type) {
        case Type::None:
            break;

        case Type::Integer:
            str = std::to_string((int)*this);
            break;

        case Type::Real:
            str = std::to_string((double)*this);
            break;

        case Type::String:
            str = (const std::string&)*this;
            break;

        case Type::Bool:
            if ((bool)*this)
                str = "True";
            else
                str = "False";
            break;

        case Type::Date:
            str = ((const Date&)*this).ToString();
            break;
    }

    return str;
}

Data Data::Default(Type t) {
    switch (t.type) {
        case Type::Integer:
            return 0;

        case Type::Real:
            return 0.0;

        case Type::String:
            return "";

        case Type::Bool:
            return false;

        case Type::Date:
            return Date(1970, 1, 1);

        case Type::None:
            throw std::invalid_argument(
                "Trying to get default value for izuna::Type::None"
            );

        default:
            throw std::invalid_argument(
                "Unknown type " + std::to_string(t.type)
            );
    }
}

}

