#include <cstdio>
#include <izuna/index.hpp>

#include <cstdint>
#include <cstring>
#include <cstdlib>

#include <string>
#include <unordered_map>
#include <vector>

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
    std::vector<std::string> tokens;
    tokens.reserve(3);

    char *str = strdup(arg.c_str());
    str[strlen(str)] = '\0';    // Removes the newline character.
    char *token = strtok(str, "\x1F");

    while (token != NULL) {
        tokens.push_back(token);
        token = strtok(NULL, "\x1F");
    }

    free(str);

    if (tokens.size() != 3) return 1;

    bool isRecord = false;

    const std::string &tokenId = tokens[0];
    const std::string &tokenName = tokens[1];
    const std::string &tokenOffset = tokens[2];

    uint32_t hashId = std::stol(tokenId);
    if (hashId == Hash("__IZUNA_RECORD__"))
        isRecord = true;

    if (isRecord)
        printf("Parsing a record.\n");
    else printf("Parsing a field.\n");

    // The 2nd field of an index string is unused, for a field.

    uint32_t _offset = std::stol(tokenOffset);
    if (!isRecord) {
        fields[hashId] = Field();
        fields.at(hashId).SetOffset(_offset);
        fields.at(hashId).SetId(hashId);
    }

    else {
        Record record{};
        record.SetId(std::stol(tokenName));
        record.SetOffset(_offset);
        records.push_back(record);
    }

    tokens.clear();

    return 0;
}

FieldErr Index::AddField(Field field) {
    if (fields.find(field.GetId()) != fields.end())
        return FieldErr::Duplicate;

    printf("From Index::AddField: ");
    for (size_t i=0; i<field.Export().length(); i++)
        printf("%02x ", field.Export().c_str()[i]);
    printf("(%ld bytes).\n", field.Export().length());
    printf("(%s)\n", field.Export().c_str());

    fields[field.GetId()] = field;
    return FieldErr::Ok;
}

void Index::AddRecord(Record record) {
    record.SetId(records.size());

    records.push_back(record);
}

void Index::CalcOffset(void) {
    offset = 0;

    for (auto &field: fields) {
        printf("Offset: %ld\n", offset);
        field.second.SetOffset(offset);

        offset += field.second.Export().length() + 1;
    }

    for (auto &record: records) {
        record.SetOffset(offset);

        offset += record.Export().length() + 1;
    }
}

const Field &Index::GetField(size_t id) const {
    return fields.at(id);
}

const std::unordered_map<uint32_t, Field>
&Index::GetFields(void) const {
    return fields;
}

std::unordered_map<uint32_t, Field>
&Index::GetFieldsMut(void) {
    return fields;
}

const std::vector<Record> &Index::GetRecords(void) const {
    return records;
}

std::vector<Record> &Index::GetRecordsMut(void) {
    return records;
}

}

