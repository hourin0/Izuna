#ifndef IZUNA_FIELD_HPP_
#define IZUNA_FIELD_HPP_ 1

#include <izuna/descriptor.hpp>

namespace izuna {

class Field : public Descriptor {
public:
    std::string ToIzunaDescriptor(void) const override;
    int FromIzunaDescriptor(const std::string&) override;

private:
};

}

#endif

