#include <izuna/record.hpp>

#include <string>

namespace izuna {

std::string Record::Export(void) const {
    std::string desc{};

    desc += std::to_string(GetId());

    return desc;
}

int Record::Import(const std::string &str) {
    (void)str;
    return 0;
}

Record &Record::AddField(const Field &f, Data d) {
    data[f.GetId()] = d;
    return *this;
}

Record &Record::AddFields(
    const std::vector<std::pair<const Field&, Data>> &dataPairs
) {
    for (const auto &dataPair: dataPairs)
        data[dataPair.first.GetId()] = dataPair.second;
    return *this;
}

}

