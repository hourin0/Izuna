#ifndef IZUNA_VECTOR_HPP_
#define IZUNA_VECTOR_HPP_ 1

#include <cstdint>

#include <vector>
#include <map>

#include <izuna/field.hpp>
#include <izuna/filter.hpp>
#include <izuna/record.hpp>

namespace izuna {

// Provides extra functionalities to the std::vector
// such as filtering and sorting.
class Vector : public std::vector<const Record*> {
public:
    // Returns reference to self, so the user can chain functions.
    // Filter() removes records for which the FilterOpt returns false.
    Vector &Filter(const FilterOpt&);
    Vector &Sort(const Field&);

    Vector(void) = default;
    Vector(const std::map<uint32_t, Record>&);

private:
};

}

#endif

