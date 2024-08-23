#include <izuna/izuna.hpp>

#include <algorithm>
#include <vector>

#include <izuna/field.hpp>
#include <izuna/record.hpp>
#include <izuna/data.hpp>

namespace izuna {

std::vector<const Record*> Izuna::Sort(const Field &field) const {
    std::vector<const Record*> sorted = this->Select();

    std::sort(
        sorted.begin(),
        sorted.end(),
        [&field](const Record *a, const Record *b) {
            const auto &data0 = a->GetData(field);
            const auto &data1 = b->GetData(field);

            return data0 < data1;
        }
    );

    return sorted;
}

std::vector<const Record*> Izuna::Sort(
    const Field &field, const FilterOpt &filter
) const {
    std::vector<const Record*> sorted = this->Select(filter);

    std::sort(
        sorted.begin(),
        sorted.end(),
        [&field](const Record *a, const Record *b) {
            const auto &data0 = a->GetData(field);
            const auto &data1 = b->GetData(field);

            return data0 < data1;
        }
    );

    return sorted;
}

}
