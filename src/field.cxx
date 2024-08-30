#include <izuna/field.hpp>

#include <cstring>

#include <string>

#include <izuna/enums.hpp>
#include <izuna/izuna.hpp>
#include <vector>

namespace izuna {

Field::Field(const std::string &name, Type type) :
    name(name),
    type(type) {

    SetId(Hash(name));
}

std::string Field::Export(void) const {
    std::string desc{};

    desc += Type::ToString(GetType()) + "\x1F";
    desc += std::to_string(GetId());

    return desc;
}

int Field::Import(const std::string &arg) {
    std::vector<std::string> tokens{};

    char *str = strdup(arg.c_str());
    char *token = strtok(str, "\x1F");

    while (token != NULL) {
        tokens.push_back(token);
        token = strtok(NULL, "\x1F");
    }

    free(str);

    const std::string &tokenType = tokens[0];
    const std::string &tokenId = tokens[1];

    if (tokenType == "Integer")
        type = Type::Integer;

    else if (tokenType == "Float")
        type = Type::Float;

    else if (tokenType == "String")
        type = Type::String;

    else
        return 1;

    SetId(std::stol(tokenId));

    tokens.clear();

    return 0;
}

Type Field::GetType(void) const {
    return type;
}

void Field::SetType(Type type) {
    this->type = type;
}

const std::string &Field::GetName(void) const {
    return this->name;
}

}

