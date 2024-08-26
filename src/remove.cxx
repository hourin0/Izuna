#include <izuna/izuna.hpp>

#include <mutex>
#include <vector>

#include <izuna/filter.hpp>

namespace izuna {

size_t Index::RemoveRecords(const FilterOpt &filter) {
    std::lock_guard<std::mutex> lock(index);

    size_t size = records.size();

    std::erase_if(
        records,
        filter.GetFilterFn()
    );

    return size - records.size();
}

}

