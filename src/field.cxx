#include <izuna/field.hpp>

#include <cstring>

#include <string>

#include <izuna/enums.hpp>
#include <izuna/izuna.hpp>
#include <vector>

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

int Field::Import(const std::string &arg) {
    std::vector<std::string*> tokens{};

    char *str = strdup(arg.c_str());
    char *token = strtok(str, "\x1F");
    while (token != NULL)
        tokens.push_back(new std::string(token));

    // TODO: move this to izuna::Type.
    if (*tokens[0] == "Integer")
        type = Type::Integer;

    else if (*tokens[0] == "Float")
        type = Type::Float;

    else if (*tokens[0] == "String")
        type = Type::String;

    else
        return 1;

    SetId(std::stoi(*tokens[1]));

    free(str);
    for (auto string: tokens)
        delete string;

    return 0;
}

Type Field::GetType(void) const {
    return type;
}

void Field::SetType(Type type) {
    this->type = type;
}

}

