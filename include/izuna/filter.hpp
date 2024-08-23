#ifndef IZUNA_FILTER_HPP_
#define IZUNA_FILTER_HPP_ 1

#include <functional>

#include <izuna/record.hpp>

namespace izuna {

struct FilterOpt {
    FilterOpt(void) {
        Filter = [](Record record) {
            (void)record;
            return true;
        };
    }

    FilterOpt(std::function<bool(const Record&)> filter) {
        Filter = filter;
    }

    // Returns true if the Record qualifies.
    std::function<bool(const Record&)> Filter;
};

}

#endif

