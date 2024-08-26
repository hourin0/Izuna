#include <izuna/izuna.hpp>

#include <vector>

#include <izuna/filter.hpp>

namespace izuna {

size_t Index::RemoveRecords(const FilterOpt &filter) {
    size_t size = records.size();

    std::erase_if(
        records,
        filter.GetFilterFn()
    );

    return size - records.size();
}

}

