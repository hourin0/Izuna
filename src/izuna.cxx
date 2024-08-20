#include "izuna/enums.hpp"
#include <izuna/izuna.hpp>

#include <cstdio>
#include <cerrno>
#include <unistd.h>

#include <filesystem>
#include <optional>
#include <system_error>

#include <izuna/field.hpp>
#include <izuna/record.hpp>
#include <vector>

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

std::vector<const Record*> Izuna::Select(void) {
    std::vector<const Record*> select{};

    for (auto record: index.GetRecords())
        select.push_back(&record);

    return select;
}

std::optional<Field> Izuna::FindField(const std::string &name) const {
    auto field = index.GetFields().find(Hash(name));
    if (field == index.GetFields().end())
        return std::nullopt;
    return field->second;
}

}

