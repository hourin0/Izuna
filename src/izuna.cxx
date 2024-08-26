#include <izuna/izuna.hpp>

#include <cerrno>
#include <cstddef>
#include <cstring>
#include <unistd.h>

#include <stdexcept>
#include <string>
#include <system_error>
#include <vector>

#include <izuna/enums.hpp>
#include <izuna/field.hpp>
#include <izuna/file.hpp>
#include <izuna/filter.hpp>
#include <izuna/record.hpp>

namespace izuna {

Izuna::Izuna(void) {
    Izuna("", Mode::Ram);
}

Izuna::Izuna(const std::string &name, Mode mode) :
    force(false),
    writing(false),
    mode(mode),
    primaryKey(Hash("__IZUNA_NOPRIM__")),
    file(GetPath(name)) { }

Izuna::~Izuna(void) {
    if (mode == Mode::Ram)
        return;

    file.Flush();
    file.Close();
}

int Izuna::Init(void) {
    std::error_code error;

    this->HandleDirs();

    if (error.value() != 0)
        return error.value();

    const std::string &path = file.GetName();

    if (access(path.c_str(), R_OK | W_OK) != 0) {
        // Permission denied if error isn't ENOENT (file not exists).
        if (errno != ENOENT) return errno;

        // Go on as usual if error is ENOENT.
        writing = true;

        if (mode != Mode::Ram)
            file.Write();
        return 0;
    }

    if (force && mode != Mode::Ram) {
        writing = true;
        file.Write();
        return 0;
    }

    file.Read();
    return 0;
}

size_t Izuna::Remove(const FilterOpt &filter) {
    return index.RemoveRecords(filter);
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
Data Izuna::ParseData(const std::string &arg, size_t *id) const {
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
    uint32_t fieldId = std::stol(tokenId);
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

    *id = fieldId;

    tokens.clear();

    return data;
}

}

