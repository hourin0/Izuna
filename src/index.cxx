#include <izuna/index.hpp>

#include <cstdint>
#include <cstring>
#include <cstdlib>

#include <mutex>
#include <string>
#include <map>

#include <izuna/enums.hpp>
#include <izuna/izuna.hpp>
#include <izuna/filter.hpp>
#include <izuna/record.hpp>

#if !defined(getline) && !defined(_GNU_SOURCE)
static int getline(char **lineptr, size_t *n, FILE *stream) {
    static char line[256];
    char *ptr;
    unsigned int len;

    if (lineptr == NULL || n == NULL) {
        errno = EINVAL;
        return -1;
    }

     if (ferror(stream))
            return -1;

     if (feof(stream))
            return -1;

     fgets(line,256,stream);

     ptr = strchr(line,'\n');
     if (ptr)
            *ptr = '\0';

     len = strlen(line);

     if ((len+1) < 256)
     {
            ptr = (char*)realloc(*lineptr, 256);
            if (ptr == NULL)
                 return(-1);
            *lineptr = ptr;
            *n = 256;
     }

     strcpy(*lineptr,line);
     return(len);
}
#endif

namespace izuna {

Index::Index(void) {
    offset = 0;
}

std::string Index::Export(void) const {
    std::string desc{};

    for (const auto &[id, field]: fields)
        desc += std::to_string(id) + "\x1F" +
                field.GetName() + "\x1F" +
                std::to_string(field.GetOffset()) +
                "\n";

    const uint32_t __IZUNA_RECORD__ = ::izuna::Hash("__IZUNA_RECORD__");
    for (const auto &[id, record]: records)
        desc += std::to_string(__IZUNA_RECORD__) + "\x1F" +
                std::to_string(record.GetId()) + "\x1F" +
                std::to_string(record.GetOffset()) +
                "\n";

    return desc;
}

int Index::Import(const std::string &arg) {
    std::lock_guard<std::mutex> lock(index);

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
    if (hashId == ::izuna::Hash("__IZUNA_RECORD__"))
        isRecord = true;

    uint32_t _offset = std::stol(tokenOffset);
    if (!isRecord) {
        fields[hashId] = Field(tokenName, Type::None);
        fields.at(hashId).SetOffset(_offset);
        fields.at(hashId).SetId(hashId);
    }

    else {
        Record record{};
        record.SetId(std::stol(tokenName));
        record.SetOffset(_offset);
        records[record.GetId()] = record;
    }

    tokens.clear();

    return 0;
}

void Index::RequestParseFields(FILE *file, size_t skip) {
    std::lock_guard<std::mutex> lock(index);

    char *line = NULL;
    size_t len = 0;

    for (auto &[id, field]: fields) {
        fseek(file, skip + field.GetOffset(), SEEK_SET);
        size_t _ = getline(&line, &len, file);
        (void)_;
        field.Import(line);
    }

    if (line)
        free(line);
}

void Index::RequestParseRecords(FILE *file, size_t skip) {
    std::lock_guard<std::mutex> lock(index);

    char *line = NULL;
    size_t len = 0;

    // Building with Arch's makepkg throws unused return value errors.
    size_t _ = 0;

    for (auto &[id, record]: records) {
        fseek(file, skip + record.GetOffset(), SEEK_SET);

#ifndef NDEBUG
        printf("Parsing record %ld.\n", (long int)record.GetId());
#endif

        _ = getline(&line, &len, file);
        size_t count = record.Import(line);
        for (size_t i=0; i<count; i++) {
            _ = getline(&line, &len, file);

            line[strlen(line)-1] = '\0';
            size_t id = 0;
            Data data = ParseData(line, id);
            const Field &field = fields.at(id);
            record.AddField(field, data);
        }
    }

    (void)_;

    if (line)
        free(line);
}

const Field &Index::AddField(Field field, size_t id) {
    std::lock_guard<std::mutex> lock(index);

    if (fields.find(field.GetId()) == fields.end())
        fields[id] = field;

    return fields.at(id);
}

void Index::AddRecord(Record record, size_t id) {
    std::lock_guard<std::mutex> lock(index);

    record.SetId(id);

#ifndef NDEBUG
    if (records.find(id) != records.end())
        printf("Overwriting record %ld.\n", (long int)record.GetId());
    else
        printf("Added record with hash %ld.\n", (long int)record.GetId());
#endif

    records[id] = record;
}

void Index::CalcOffset(void) {
    std::lock_guard<std::mutex> lock(index);

    offset = 0;

    for (auto &field: fields) {
        field.second.SetOffset(offset);

        offset += field.second.Export().length() + 1;
    }

    for (auto &record: records) {
        record.second.SetOffset(offset);

        offset += record.second.Export().length();
    }
}

size_t Index::RemoveRecords(const FilterOpt &filter) {
    std::lock_guard<std::mutex> lock(index);

    size_t prevSize = records.size();

    auto begin = records.begin();
    auto end = records.end();
    for (; begin != end;) {
        if (filter.Qualified(begin->second))
            begin = records.erase(begin);
        else
            begin++;
    }

    return prevSize - records.size();
}

void Index::UpdateRecords(const Field &f, Data d, const FilterOpt &filter) {
    std::lock_guard<std::mutex> lock(index);

    for (auto &pair: records) {
        Record &record = pair.second;
        if (filter.Qualified(record))
            record.AddField(f, d);
    }
}

const Field &Index::GetField(size_t id) const {
    return fields.at(id);
}

const std::unordered_map<uint32_t, Field>
&Index::GetFields(void) const {
    return fields;
}

const std::map<uint32_t, Record>
&Index::GetRecords(void) const {
    return records;
}

Data Index::ParseData(const std::string &arg, size_t &id) const {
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
    const Field &field = GetField(fieldId);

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

        case Type::Date:
            data = Data(Date::FromString(tokenType, "/"));
            break;

        case Type::Bool:
            if (tokenType == "True")
                data = Data(true);
            else
                data = Data(true);
            break;

        default:
            break;
    }

    id = fieldId;

    tokens.clear();

    return data;
}

uint32_t Index::Hash(const Record &record, size_t primaryKey) const {
    static const size_t pkDefault = ::izuna::Hash("__IZUNA_NOPRIM__");
    if (primaryKey != pkDefault) {
        Data data = record.GetData(fields.at(primaryKey)).value();
        return ::izuna::Hash(data.ToString());
    }
    else
        return ::izuna::Hash(record.Export());
}

}

