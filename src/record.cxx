#include <izuna/record.hpp>

#include <cstdio>
#include <cstring>

#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <izuna/enums.hpp>

namespace izuna {

Record::Record(void) {
    SetId(0);
    data = {};
}

Record::Record(
    const std::vector<std::pair<const Field&, Data>> &pairs
) {
    SetId(0);
    AddFields(pairs);
}

std::string Record::Export(void) const {
    std::string desc{};

    desc += "Record\x1F" +
            std::to_string(GetId()) + "\x1F" +
            std::to_string(data.size()) + '\n';

    for (const auto &attribute: data)
        desc += std::to_string(attribute.first) + "\x1F" +
                attribute.second.ToString() + '\n';

    return desc;
}

int Record::Import(const std::string &arg) {
    std::vector<std::string> tokens{};

    char *str = strdup(arg.c_str());
    char *token = strtok(str, "\x1F");

    while (token != NULL) {
        tokens.push_back(token);
        token = strtok(NULL, "\x1F");
    }

    free(str);

    const std::string &tokenType = tokens[0];
    const std::string &tokenId = tokens[1];
    const std::string &tokenCount = tokens[2];

    if (tokenType != "Record")
        throw std::runtime_error("Not a record, string is " + arg);

    size_t id = std::stol(tokenId);
    this->SetId(id);

    size_t count = std::stol(tokenCount);
    data.reserve(count);
    return count;
}

Record &Record::AddField(const Field &f, Data d) {
    if (d.GetType() != f.GetType())
        throw std::invalid_argument(
            "Field " + std::to_string(f.GetId()) + " requires " +
            ToString(f.GetType()) + ", got " +
            d.ToString() + " (" +
            ToString(d.GetType()) + ")."
        );

    else data[f.GetId()] = d;
    return *this;
}

Record &Record::AddFields(
    const std::vector<std::pair<const Field&, Data>> &dataPairs
) {
    for (const auto &dataPair: dataPairs)
        AddField(dataPair.first, dataPair.second);
    return *this;
}

std::optional<Data> Record::GetData(const Field &field) const {
    if (data.empty())
        return std::nullopt;

    auto d = data.find(field.GetId());

    if (d == data.end())
        return std::nullopt;

    return d->second;
}

}

