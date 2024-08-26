#include <izuna/izuna.hpp>

#include <vector>

#include <izuna/filter.hpp>

namespace izuna {

void Izuna::Remove(const FilterOpt &filter) {
    auto &records = index.GetRecordsMut();

    std::erase_if(
        records,
        filter.GetFilterFn()
    );
}

}

