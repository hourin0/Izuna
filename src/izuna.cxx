#include <izuna/izuna.hpp>

#include <cstdio>
#include <cerrno>
#include <unistd.h>

#include <filesystem>
#include <stdexcept>
#include <string>
#include <sstream>
#include <system_error>
#include <vector>

#include <izuna/enums.hpp>
#include <izuna/field.hpp>
#include <izuna/record.hpp>

namespace izuna {

Izuna::Izuna(const std::string &name) {
    path = std::filesystem::path(".izuna/" + name + ".izn");
    primaryKey = Hash("__IZUNA_NOPRIM__");
    writing = false;
}

Izuna::~Izuna(void) {
    fflush(buffer);
    fclose(buffer);
}

int Izuna::Init(void) {
    namespace fs = std::filesystem;

    std::error_code error;

    if (!fs::exists(".izuna/"))
        fs::create_directory(".izuna/", error);

    if (error.value() != 0)
        return error.value();

    if (access(path.c_str(), R_OK | W_OK) != 0) {
        // Permission denied if error isn't ENOENT (file not exists).
        if (errno != ENOENT) return errno;

        // Go on as usual if error is ENOENT.
        writing = true;
        buffer = fopen(path.c_str(), "w");
        if (buffer == nullptr)
            return errno;
        return 0;
    }

    if (force) {
        writing = true;
        buffer = fopen(path.c_str(), "w");
        if (buffer == nullptr)
            return errno;
        return 0;
    }

    buffer = fopen(path.c_str(), "r");
    if (buffer == nullptr)
        return errno;
    return 0;
}

FieldErr Izuna::AddField(Field field, bool isPrimary) {
    if (isPrimary && primaryKey != Hash("__IZUNA_NOPRIM__"))
        return FieldErr::PrimaryDuplicate;

    return index.AddField(field);
}

void Izuna::AddRecord(Record record) {
    index.AddRecord(record);
}

void Izuna::ForceWrite(void) {
    force = true;
}

std::vector<Record> Izuna::SelectWithCopy(void) {
    std::vector<Record> select{};

    for (auto record: index.GetRecords())
        select.push_back(record);

    return select;
}

const Field &Izuna::FindField(const std::string &name) const {
    uint32_t hash = Hash(name);
    auto field = index.GetFields().find(Hash(name));

    if (field == index.GetFields().end())
        throw std::out_of_range(
            "Field " + name + " (izuna::Hash() value " +
            std::to_string(hash) + ") not found."
        );

    return field->second;
}

// TODO: check if this works.
Data Izuna::ParseData(const std::string &arg) const {
    Data data{};

    std::stringstream str(arg);
    std::string token{};
    std::vector<std::string> tokens{};
    while (std::getline(str, token, '\x1F'))
        tokens.push_back(token);

    // Getting field from the Index.
    uint32_t fieldId = std::stoi(tokens[0]);
    const Field &field = index.GetField(fieldId);

    switch (field.GetType()) {
        case Type::Float:
            data = Data(std::stof(tokens[1]));
            break;

        case Type::Integer:
            data = Data(std::stoi(tokens[1]));
            break;

        case Type::String:
            data = Data(tokens[1]);
            break;
    }

    return data;
}

}

