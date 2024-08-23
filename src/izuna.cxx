#include <izuna/izuna.hpp>

#include <cerrno>
#include <cstring>
#include <unistd.h>

#include <algorithm>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

#include <izuna/enums.hpp>
#include <izuna/field.hpp>
#include <izuna/filter.hpp>
#include <izuna/record.hpp>

namespace izuna {

std::string Izuna::GetPath(const std::string &name) const {
    std::string path{};

    switch (mode) {
        case Mode::Ram:
            break;

        case Mode::Normal:
            path = ".izuna/" + name;
            break;

        case Mode::File:
            path = name;
            break;

        case Mode::System:
            // TODO: implement for Windows, *nix.
            break;
    }

    path += ".izn";

    return path;
}

void Izuna::HandleDirs(void) {
    namespace fs = std::filesystem;

    switch (mode) {
        case Mode::Normal:
            if (!fs::exists(".izuna/"))
                fs::create_directory(".izuna/");

        case Mode::File:
            break;

        case Mode::System:
            // TODO: implement for Windows, *nix.
            break;

        case Mode::Ram:
            break;
    }
}

Izuna::Izuna(void) {
    Izuna("", Mode::Ram);
}

Izuna::Izuna(const std::string &name, Mode mode) {
    primaryKey = Hash("__IZUNA_NOPRIM__");
    writing = false;
    force = false;
    this->mode = mode;
    path = GetPath(name);
}

Izuna::~Izuna(void) {
    if (mode == Mode::Ram)
        return;

    fflush(buffer);
    fclose(buffer);
}

int Izuna::Init(void) {
    std::error_code error;

    this->HandleDirs();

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

std::vector<Record> Izuna::SelectWithCopy(void) const {
    std::vector<Record> select{};

    for (const auto &record: index.GetRecords())
        select.push_back(record);

    return select;
}

std::vector<Record> Izuna::SelectWithCopy(const FilterOpt &opt) const {
    std::vector<Record> select{};

    for (const auto &record: index.GetRecords())
        if (opt.Qualified(record)) select.push_back(record);

    return select;
}

std::vector<const Record*> Izuna::Select(void) const {
    std::vector<const Record*> select{};

    for (const auto &record: index.GetRecords())
        select.push_back(&record);

    return select;
}

std::vector<const Record*> Izuna::Select(const FilterOpt &opt) const {
    std::vector<const Record*> select{};

    for (const auto &record: index.GetRecords())
        if (opt.Qualified(record)) select.push_back(&record);

    return select;
}

std::vector<const Record*> Izuna::Sort(const Field &field) const {
    std::vector<const Record*> sorted = this->Select();

    std::sort(
        sorted.begin(),
        sorted.end(),
        [&field](const Record *a, const Record *b) {
            const auto &data0 = a->GetData(field);
            const auto &data1 = b->GetData(field);

            return data0 < data1;
        }
    );

    return sorted;
}

std::vector<const Record*> Izuna::Sort(
    const Field &field, const FilterOpt &filter
) const {
    std::vector<const Record*> sorted = this->Select(filter);

    std::sort(
        sorted.begin(),
        sorted.end(),
        [&field](const Record *a, const Record *b) {
            const auto &data0 = a->GetData(field);
            const auto &data1 = b->GetData(field);

            return data0 < data1;
        }
    );

    return sorted;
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
    std::vector<std::string> tokens{};

    char *str = strdup(arg.c_str());
    char *token = strtok(str, "\x1F");

    while (token != NULL) {
        tokens.push_back(token);
        token = strtok(NULL, "\x1F");
    }

    free(str);

    const std::string &tokenId = tokens[0];
    const std::string &tokenType = tokens[1];

    // Getting field from the Index.
    uint32_t fieldId = std::stoi(tokenId);
    const Field &field = index.GetField(fieldId);

    Data data{};

    // TODO: implement FromString() for izuna::Type.
    switch (field.GetType()) {
        case Type::Float:
            data = Data(std::stof(tokenType));
            break;

        case Type::Integer:
            data = Data(std::stoi(tokenType));
            break;

        case Type::String:
            data = Data(tokenType);
            break;

        default:
            break;
    }

    tokens.clear();

    return data;
}

}

