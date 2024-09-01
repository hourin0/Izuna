#include <izuna/izuna.hpp>

#include <izuna/field.hpp>
#include <izuna/record.hpp>
#include <izuna/data.hpp>

namespace izuna {

Vector Izuna::Sort(
    const Field &field,
    const FilterOpt &filter
) const {

    Vector sorted = this->Select(filter);
    sorted.Sort(field);
    return sorted;
}

}
