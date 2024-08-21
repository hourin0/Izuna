#include <izuna/index.hpp>

#include <cstdint>

#include <string>
#include <unordered_map>

#include <izuna/enums.hpp>
#include <izuna/izuna.hpp>
#include <izuna/record.hpp>

namespace izuna {

Index::Index(void) {
    offset = 0;
}

std::string Index::Export(void) const {
    std::string desc{};

    for (auto field: fields)
        desc += std::to_string(field.first) + "\x1F" +
                "unnamed field" + "\x1F" +
                std::to_string(field.second.GetOffset()) +
                "\n";

    const uint32_t __IZUNA_RECORD__ = Hash("__IZUNA_RECORD__");
    for (size_t i=0; i<records.size(); i++)
        desc += std::to_string(__IZUNA_RECORD__) + "\x1F" +
                std::to_string(i) + "\x1F" +
                std::to_string(records.at(i).GetOffset()) +
                "\n";

    return desc;
}

int Index::Import(const std::string &arg) {
    std::stringstream str(arg);
    std::string token{};
    std::vector<std::string> tokens{};
    while (std::getline(str, token, '\x1F'))
        tokens.push_back(token);

    bool isRecord = false;

    uint32_t hashId = std::stoi(tokens[0]);
    if (hashId == Hash("__IZUNA_RECORD__"))
        isRecord = true;

    // The 2nd field of an index string is unused.

    uint32_t _offset = std::stoi(tokens[2]);
    if (!isRecord) {
        fields[hashId] = Field();
        fields.at(hashId).SetOffset(_offset);
    }

    else {
        records.push_back(Record());
        records.end()->SetOffset(_offset);
    }

    return 0;
}

FieldErr Index::AddField(Field field) {
    if (fields.find(field.GetId()) != fields.end())
        return FieldErr::Duplicate;

    field.SetOffset(offset);
    offset += field.Export().length();

    fields[field.GetId()] = field;
    return FieldErr::Ok;
}

void Index::AddRecord(Record record) {
    record.SetOffset(offset);
    record.SetId(records.size());
    offset += record.Export().length();

    records.push_back(record);
}

const Field &Index::GetField(size_t id) const {
    return fields.at(id);
}

const std::unordered_map<uint32_t, Field>
&Index::GetFields(void) const {
    return fields;
}

const std::vector<Record> &Index::GetRecords(void) const {
    return records;
}

}

