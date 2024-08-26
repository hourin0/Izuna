#include <izuna/izuna.hpp>

#include <vector>

#include <izuna/record.hpp>
#include <izuna/filter.hpp>
#include <izuna/record.hpp>

namespace izuna {

std::vector<Record> Izuna::SelectWithCopy(const FilterOpt &opt) const {
    std::vector<Record> select{};

    for (const auto &record: index.GetRecords())
        if (opt.Qualified(record.second))
            select.push_back(record.second);

    return select;
}

std::vector<const Record*> Izuna::Select(const FilterOpt &opt) const {
    std::vector<const Record*> select{};

    for (const auto &record: index.GetRecords())
        if (opt.Qualified(record.second))
            select.push_back(&record.second);

    return select;
}

}
