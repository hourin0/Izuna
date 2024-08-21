#include <izuna/index.hpp>

#include <cstdint>

#include <algorithm>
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

int Index::Import(const std::string &_arg) {
    // Trim trailing newline.
    // If I don't use new it crashes.
    std::string *arg = new std::string(_arg);
    arg->erase(std::remove(arg->begin(), arg->end(), '\n'), arg->end());
    if (arg->length() < 1) return 0;

    std::stringstream str(*arg);
    std::string token{};
    std::vector<std::string> tokens{};
    printf("Index::Import(): ");
    while (std::getline(str, token, '\x1F')) {
        tokens.push_back(token);
        printf("%s, ", token.c_str());
    }
    putchar('\n');

    if (tokens.size() != 3) return 1;

    bool isRecord = false;

    uint32_t hashId = std::stol(tokens[0]);
    if (hashId == Hash("__IZUNA_RECORD__"))
        isRecord = true;

    if (isRecord)
        printf("Parsing a record.\n");
    else printf("Parsing a field.\n");

    // The 2nd field of an index string is unused, for a field.

    uint32_t _offset = std::stol(tokens[2]);
    if (!isRecord) {
        fields[hashId] = Field();
        fields.at(hashId).SetOffset(_offset);
    }

    else {
        Record record{};
        record.SetId(std::stol(tokens[1]));
        record.SetOffset(_offset);
        records.push_back(record);
    }

    delete arg;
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

