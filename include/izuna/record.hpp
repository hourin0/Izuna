#ifndef IZUNA_RECORD_HPP_
#define IZUNA_RECORD_HPP_ 1

#include <utility>
#include <vector>

#include <izuna/descriptor.hpp>
#include <izuna/data.hpp>
#include <izuna/field.hpp>

namespace izuna {

class Record : public Descriptor {
public:
    std::string Export(void) const override;
    int Import(const std::string&) override;

private:
    // An array of Field metadata - Field data pairs.
    std::vector<std::pair<const Field&, Data>> data;
};

}

#endif

