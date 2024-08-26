#ifndef IZUNA_FILTER_HPP_
#define IZUNA_FILTER_HPP_ 1

#include <functional>

#include <izuna/record.hpp>

namespace izuna {

class FilterOpt {
public:
    FilterOpt(void) {
        this->filter = [](const Record &record) {
            (void)record;
            return true;
        };
    }

    FilterOpt(std::function<bool(const Record&)> filter)
        : filter(filter) { }

    bool Qualified(const Record &record) const {
        return filter(record);
    }

    const std::function<bool(const Record&)> GetFilterFn(void) const {
        return filter;
    }

private:
    std::function<bool(const Record&)> filter;
};

}

#endif

