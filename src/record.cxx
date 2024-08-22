#include "izuna/enums.hpp"
#include <cstdio>
#include <izuna/record.hpp>

#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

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

int Record::Import(const std::string &str) {
    (void)str;
    return 0;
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

