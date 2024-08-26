#include <izuna/izuna.hpp>

#include <vector>

#include <izuna/filter.hpp>

namespace izuna {

size_t Izuna::Remove(const FilterOpt &filter) {
    auto &records = index.GetRecordsMut();

    return std::erase_if(
        records,
        filter.GetFilterFn()
    );
}

}

