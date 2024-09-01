#include <cstdint>
#include <izuna/vector.hpp>

#include <algorithm>

#include <izuna/field.hpp>
#include <izuna/filter.hpp>
#include <izuna/record.hpp>

namespace izuna {

Vector &Vector::Filter(const FilterOpt &filter) {
    auto begin = this->begin();
    auto end = this->end();

    // wtf...
    this->erase(
        std::remove_if(
            begin,
            end,
            [&](const Record *r) {
                return !filter.Qualified(*r);
            }
        ),
        end
    );

    return *this;
}

Vector &Vector::Sort(const Field &field) {
    std::sort(
        this->begin(),
        this->end(),
        [&field](const Record *a, const Record *b) {
            const auto &data0 = a->GetData(field);
            const auto &data1 = b->GetData(field);

            return data0 < data1;
        }
    );

    return *this;
}

Vector::Vector(const std::map<uint32_t, Record> &map) {
    for (const auto &[id, record]: map)
        this->push_back(&record);

    (void)map;
}

}

