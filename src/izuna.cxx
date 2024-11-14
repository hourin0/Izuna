#include <izuna/izuna.hpp>

#include <cstdio>
#include <cerrno>
#include <cstddef>
#include <cstring>
#include <unistd.h>

#include <stdexcept>
#include <string>
#include <system_error>

#include <izuna/enums.hpp>
#include <izuna/field.hpp>
#include <izuna/file.hpp>
#include <izuna/filter.hpp>
#include <izuna/index.hpp>
#include <izuna/record.hpp>

namespace izuna {

Izuna::Izuna(void) :
    force(false),
    writing(false),
    mode(Mode::Ram),
    firstTime(false) { }

Izuna::Izuna(const std::string &name, Mode mode) :
    force(false),
    writing(false),
    mode(mode),
    file(GetPath(name)),
    firstTime(false) { }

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

    primaryKey = Hash("__IZUNA_NOPRIM__");

    // Shouldn't open anything in RAM mode.
    if (mode == Mode::Ram)
        return 0;

    // If file doesn't exist.
    if (access(path.c_str(), R_OK | W_OK) != 0) {
        // Permission denied if error isn't ENOENT (file not exists).
        if (errno != ENOENT)
            return errno;

        // Go on as usual if error is ENOENT.
        writing = true;

        firstTime = true;

        file.Write();
        return 0;
    }

    if (force) {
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

void Izuna::Update(const Field &f, Data d, const FilterOpt &filter) {
    return index.UpdateRecords(f, d, filter);
}

const Field &Izuna::AddField(Field field, bool isPrimary) {
    if (isPrimary && field.GetId() == primaryKey)
        return index.GetField(primaryKey);

    if (isPrimary && primaryKey != Hash("__IZUNA_NOPRIM__"))
        throw std::invalid_argument(
            "Table already have a primary key"
        );

    if (isPrimary)
        primaryKey = field.GetId();

    return index.AddField(field, field.GetId());
}

const Field &Izuna::AddField(const std::string &name, Type type, bool isPrimary) {
    return this->AddField(Field(name, type), isPrimary);
}

void Izuna::AddRecord(Record record) {
    if (primaryKey == Hash("__IZUNA_NOPRIM__")) {
        size_t id = Hash(record.Export());
        index.AddRecord(record, id);
        return;
    }

    if (!record.GetData(index.GetField(primaryKey)).has_value())
        throw std::invalid_argument(
            "Record just added doesn't have value for primary key " +
            std::to_string(primaryKey) + "."
        );

    size_t id = index.Hash(record, primaryKey);

    index.AddRecord(record, id);
}

void Izuna::ForceWrite(void) {
    force = true;
}

const Field &Izuna::FindField(const std::string &name) const {
    uint32_t hash = Hash(name);
    const auto &field = index.GetFields().find(Hash(name));

    if (field == index.GetFields().end())
        throw std::out_of_range(
            "Field " + name + " (izuna::Hash() value " +
            std::to_string(hash) + ") not found."
        );

    return field->second;
}

const Record &Izuna::FindByPk(const Data &data) const {
    if (primaryKey == Hash("__IZUNA_NOPRIM__"))
        throw std::runtime_error("Primary key is not added.");

    if (data.GetType() != index.GetField(primaryKey).GetType())
        throw std::invalid_argument(
            "Primary key has type " +
            Type::ToString(index.GetField(primaryKey).GetType()) +
            ", got " + data.ToString() +
            "(" + Type::ToString(data.GetType())  + ")."
        );

    return index.GetRecords().at(Hash(data.ToString()));
}

std::optional<RecordRef> Izuna::TryFindByPk(const Data &data) const {
    if (primaryKey == Hash("__IZUNA_NOPRIM__"))
        throw std::runtime_error("Primary key is not added.");

    if (data.GetType() != index.GetField(primaryKey).GetType())
        throw std::invalid_argument(
            "Primary key has type " +
            Type::ToString(index.GetField(primaryKey).GetType()) +
            ", got " + data.ToString() +
            "(" + Type::ToString(data.GetType())  + ")."
        );

    auto &table = index.GetRecords();
    auto findResult = table.find(Hash(data.ToString()));
    if (findResult == table.end())
        return std::nullopt;
    return table.at(findResult->first);
}

const Index &Izuna::GetIndex(void) const {
    return index;
}

Index &Izuna::GetIndexMut(void) {
    return index;
}

bool Izuna::DoesFileExist(void) const {
    return !firstTime;
}

}

